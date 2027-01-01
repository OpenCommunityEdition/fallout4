#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x141bc5e90
// NiMainSDM::NiMainSDM   nimainsdm.cpp:41
namespace f4m_141bc5ea0 {
extern uint32_t siCounter;

void ShutdownSceneObjectTypes();
void NiMainSDM_Init();
void NiStaticDataManager_SetRootLibrary(void (*initializer)(), void (*shutdown)());

void* NiMainSDM_ctor(void* object)
{
    if (siCounter++ == 0)
        NiStaticDataManager_SetRootLibrary(NiMainSDM_Init, ShutdownSceneObjectTypes);
    return object;
}
}   // namespace f4m_141bc5ea0

// @f4 0x141bc5ed0
// NiMainSDM::Init   nimainsdm.cpp:69
namespace f4m_141bc5ee0 {
// Runs once: initialises the scene graph library's subsystems and default values, then registers the creation
// function of every streamable object class by its class name.

class NiObject;

typedef NiObject* (*CreateFunction)();

extern bool NiMainSDM_ms_bInitialized;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float NiAVObject_NullBoundS;
extern float DAT_145c08f54;
extern float DAT_145c08f58;
extern float DAT_145c08f5c;

void BSPointerAllocator_SDMInit();
void CreateSinTable();
void NiAlphaProperty_SDMInit();
void NiFogProperty_SDMInit();
void NiShadeProperty_SDMInit();
void NiStream_RegisterLoader(const char* className, CreateFunction create);
void NiStream_SDMInit();
NiObject* NiAdditionalGeometryData_CreateObject();
NiObject* NiAlphaAccumulator_CreateObject();
NiObject* NiAlphaProperty_CreateObject();
NiObject* NiAmbientLight_CreateObject();
NiObject* NiParticles_CreateObject();
NiObject* NiParticlesData_CreateObject();
NiObject* NiBillboardNode_CreateObject();
NiObject* NiBinaryExtraData_CreateObject();
NiObject* NiBooleanExtraData_CreateObject();
NiObject* NiBSPNode_CreateObject();
NiObject* NiCamera_CreateObject();
NiObject* BSPositionData_CreateObject();
NiObject* NiNode_CreateObject();
NiObject* NiColorExtraData_CreateObject();
NiObject* NiDefaultAVObjectPalette_CreateObject();
NiObject* NiDirectionalLight_CreateObject();
NiObject* NiExtraData_CreateObject();
NiObject* NiFloatExtraData_CreateObject();
NiObject* NiFloatsExtraData_CreateObject();
NiObject* NiFogProperty_CreateObject();
NiObject* NiIntegerExtraData_CreateObject();
NiObject* NiIntegersExtraData_CreateObject();
NiObject* NiParticleMeshes_CreateObject();
NiObject* NiParticleMeshesData_CreateObject();
NiObject* NiPointLight_CreateObject();
void BSSkin_RegisterLoaders();
NiObject* NiParticlesData_CreateOldRotatingParticlesObject();
NiObject* NiShadeProperty_CreateObject();
NiObject* NiSkinData_CreateObject();
NiObject* NiSkinInstance_CreateObject();
NiObject* NiSkinPartition_CreateObject();
NiObject* NiSpotLight_CreateObject();
NiObject* NiStringExtraData_CreateObject();
NiObject* NiStringsExtraData_CreateObject();
NiObject* NiSwitchNode_CreateObject();
NiObject* NiSwitchStringExtraData_CreateObject();
NiObject* NiTriShape_CreateObject();
NiObject* BSSegmentedTriShape_CreateObject();
NiObject* NiTriShapeData_CreateObject();
NiObject* NiTriStrips_CreateObject();
NiObject* NiTriStripsData_CreateObject();
NiObject* BSLODTriShape_CreateObject();
NiObject* NiVectorExtraData_CreateObject();
NiObject* BSTriShape_CreateObject();
NiObject* BSGeometrySegmentData_CreateObject();
void NiPoint3_SDMInit();

void NiMainSDM_Init()
{
    if (NiMainSDM_ms_bInitialized)
        return;
    NiMainSDM_ms_bInitialized = true;
    BSPointerAllocator_SDMInit();
    CreateSinTable();
    NiAlphaProperty_SDMInit();
    NiFogProperty_SDMInit();
    NiShadeProperty_SDMInit();
    NiAVObject_NullBoundS = NiPoint3_ZERO;
    DAT_145c08f54 = DAT_145c08da4;
    DAT_145c08f58 = DAT_145c08da8;
    DAT_145c08f5c = 0.0f;
    NiStream_SDMInit();
    NiStream_RegisterLoader("NiAdditionalGeometryData", NiAdditionalGeometryData_CreateObject);
    NiStream_RegisterLoader("NiAlphaAccumulator", NiAlphaAccumulator_CreateObject);
    NiStream_RegisterLoader("NiAlphaProperty", NiAlphaProperty_CreateObject);
    NiStream_RegisterLoader("NiAmbientLight", NiAmbientLight_CreateObject);
    NiStream_RegisterLoader("NiAutoNormalParticles", NiParticles_CreateObject);
    NiStream_RegisterLoader("NiAutoNormalParticlesData", NiParticlesData_CreateObject);
    NiStream_RegisterLoader("NiBillboardNode", NiBillboardNode_CreateObject);
    NiStream_RegisterLoader("NiBinaryExtraData", NiBinaryExtraData_CreateObject);
    NiStream_RegisterLoader("NiBooleanExtraData", NiBooleanExtraData_CreateObject);
    NiStream_RegisterLoader("NiBSPNode", NiBSPNode_CreateObject);
    NiStream_RegisterLoader("NiCamera", NiCamera_CreateObject);
    NiStream_RegisterLoader("BSPositionData", BSPositionData_CreateObject);
    NiStream_RegisterLoader("NiClusterAccumulator", NiAlphaAccumulator_CreateObject);
    NiStream_RegisterLoader("NiCollisionSwitch", NiNode_CreateObject);
    NiStream_RegisterLoader("NiColorExtraData", NiColorExtraData_CreateObject);
    NiStream_RegisterLoader("NiDefaultAVObjectPalette", NiDefaultAVObjectPalette_CreateObject);
    NiStream_RegisterLoader("NiDirectionalLight", NiDirectionalLight_CreateObject);
    NiStream_RegisterLoader("NiExtraData", NiExtraData_CreateObject);
    NiStream_RegisterLoader("NiFloatExtraData", NiFloatExtraData_CreateObject);
    NiStream_RegisterLoader("NiFloatsExtraData", NiFloatsExtraData_CreateObject);
    NiStream_RegisterLoader("NiFogProperty", NiFogProperty_CreateObject);
    NiStream_RegisterLoader("NiIntegerExtraData", NiIntegerExtraData_CreateObject);
    NiStream_RegisterLoader("NiIntegersExtraData", NiIntegersExtraData_CreateObject);
    NiStream_RegisterLoader("NiNode", NiNode_CreateObject);
    NiStream_RegisterLoader("NiParticleMeshes", NiParticleMeshes_CreateObject);
    NiStream_RegisterLoader("NiParticleMeshesData", NiParticleMeshesData_CreateObject);
    NiStream_RegisterLoader("NiParticles", NiParticles_CreateObject);
    NiStream_RegisterLoader("NiParticlesData", NiParticlesData_CreateObject);
    NiStream_RegisterLoader("NiPointLight", NiPointLight_CreateObject);
    BSSkin_RegisterLoaders();
    NiStream_RegisterLoader("NiRotatingParticles", NiParticles_CreateObject);
    NiStream_RegisterLoader("NiRotatingParticlesData", NiParticlesData_CreateOldRotatingParticlesObject);
    NiStream_RegisterLoader("NiShadeProperty", NiShadeProperty_CreateObject);
    NiStream_RegisterLoader("NiSkinData", NiSkinData_CreateObject);
    NiStream_RegisterLoader("NiSkinInstance", NiSkinInstance_CreateObject);
    NiStream_RegisterLoader("NiSkinPartition", NiSkinPartition_CreateObject);
    NiStream_RegisterLoader("NiSpotLight", NiSpotLight_CreateObject);
    NiStream_RegisterLoader("NiStringExtraData", NiStringExtraData_CreateObject);
    NiStream_RegisterLoader("NiStringsExtraData", NiStringsExtraData_CreateObject);
    NiStream_RegisterLoader("NiSwitchNode", NiSwitchNode_CreateObject);
    NiStream_RegisterLoader("NiSwitchStringExtraData", NiSwitchStringExtraData_CreateObject);
    NiStream_RegisterLoader("NiTriShape", NiTriShape_CreateObject);
    NiStream_RegisterLoader("BSSegmentedTriShape", BSSegmentedTriShape_CreateObject);
    NiStream_RegisterLoader("NiTriShapeData", NiTriShapeData_CreateObject);
    NiStream_RegisterLoader("NiTriStrips", NiTriStrips_CreateObject);
    NiStream_RegisterLoader("NiTriStripsData", NiTriStripsData_CreateObject);
    NiStream_RegisterLoader("BSLODTriShape", BSLODTriShape_CreateObject);
    NiStream_RegisterLoader("NiVectorExtraData", NiVectorExtraData_CreateObject);
    NiStream_RegisterLoader("BSTriShape", BSTriShape_CreateObject);
    NiStream_RegisterLoader("BSGeometrySegmentData", BSGeometrySegmentData_CreateObject);
    NiPoint3_SDMInit();
}
}   // namespace f4m_141bc5ee0

// @f4 0x141bc6300
// NiMainSDM::Shutdown   nimainsdm.cpp:174
namespace f4m_141bc6310 {
extern bool NiMainSDM_ms_bInitialized;
void NiStream_UnregisterLoader(const char* typeName);
void BSSkin_UnregisterLoaders();
void NiAlphaProperty_SDMShutdown();
void NiFogProperty_SDMShutdown();
void NiShadeProperty_SDMShutdown();
void NiStream_SDMShutdown();
void NiPoint3_SDMShutdown();
void NiTAbstractPoolAllocator_SDMShutdown();
void NiTAbstractPoolAllocatorSingleThread_SDMShutdown();
void BSPointerAllocator_SDMShutdown();
void BSPointerAllocatorSingleThread_SDMShutdown();

// src: scene class names passed to the type unregistration routine during shutdown.
void ShutdownSceneObjectTypes()
{
    if (!NiMainSDM_ms_bInitialized)
        return;

    NiMainSDM_ms_bInitialized = false;
    NiStream_UnregisterLoader("BSPackedAdditionalGeometryData");
    NiStream_UnregisterLoader("NiAdditionalGeometryData");
    NiStream_UnregisterLoader("NiAlphaAccumulator");
    NiStream_UnregisterLoader("NiAlphaProperty");
    NiStream_UnregisterLoader("NiAmbientLight");
    NiStream_UnregisterLoader("NiAutoNormalParticles");
    NiStream_UnregisterLoader("NiAutoNormalParticlesData");
    NiStream_UnregisterLoader("NiBillboardNode");
    NiStream_UnregisterLoader("NiBinaryExtraData");
    NiStream_UnregisterLoader("NiBooleanExtraData");
    NiStream_UnregisterLoader("NiBSPNode");
    NiStream_UnregisterLoader("NiCamera");
    NiStream_UnregisterLoader("NiClusterAccumulator");
    NiStream_UnregisterLoader("NiCollisionSwitch");
    NiStream_UnregisterLoader("NiColorExtraData");
    NiStream_UnregisterLoader("NiDefaultAVObjectPalette");
    NiStream_UnregisterLoader("NiDirectionalLight");
    NiStream_UnregisterLoader("NiExtraData");
    NiStream_UnregisterLoader("NiFloatExtraData");
    NiStream_UnregisterLoader("NiFloatsExtraData");
    NiStream_UnregisterLoader("NiFogProperty");
    NiStream_UnregisterLoader("NiIntegerExtraData");
    NiStream_UnregisterLoader("NiIntegersExtraData");
    NiStream_UnregisterLoader("NiLines");
    NiStream_UnregisterLoader("NiLinesData");
    NiStream_UnregisterLoader("NiNode");
    NiStream_UnregisterLoader("NiPalette");
    NiStream_UnregisterLoader("NiParticleMeshes");
    NiStream_UnregisterLoader("NiParticleMeshesData");
    NiStream_UnregisterLoader("NiParticles");
    NiStream_UnregisterLoader("NiParticlesData");
    NiStream_UnregisterLoader("NiPersistentSrcTextureRendererData");
    NiStream_UnregisterLoader("NiPixelData");
    NiStream_UnregisterLoader("NiPointLight");
    NiStream_UnregisterLoader("NiRotatingParticles");
    NiStream_UnregisterLoader("NiRotatingParticlesData");
    NiStream_UnregisterLoader("NiShadeProperty");
    NiStream_UnregisterLoader("NiSkinData");
    NiStream_UnregisterLoader("NiSkinInstance");
    NiStream_UnregisterLoader("NiSkinPartition");
    NiStream_UnregisterLoader("NiScreenElements");
    NiStream_UnregisterLoader("NiScreenElementsData");
    NiStream_UnregisterLoader("NiTexture");
    NiStream_UnregisterLoader("NiSpotLight");
    NiStream_UnregisterLoader("NiStringExtraData");
    NiStream_UnregisterLoader("NiStringsExtraData");
    NiStream_UnregisterLoader("NiSwitchNode");
    NiStream_UnregisterLoader("NiSwitchStringExtraData");
    NiStream_UnregisterLoader("NiTriShape");
    NiStream_UnregisterLoader("NiTriShapeData");
    NiStream_UnregisterLoader("NiTriShapeDynamicData");
    NiStream_UnregisterLoader("NiTriStrips");
    NiStream_UnregisterLoader("NiTriStripsData");
    NiStream_UnregisterLoader("NiTriStripsDynamicData");
    NiStream_UnregisterLoader("NiVectorExtraData");
    NiStream_UnregisterLoader("BSLODTriShape");
    NiStream_UnregisterLoader("BSTriShape");
    NiStream_UnregisterLoader("BSCombinedTriShape");
    NiStream_UnregisterLoader("BSGeometrySegmentData");
    BSSkin_UnregisterLoaders();
    NiStream_UnregisterLoader("NiScreenGeometry");
    NiStream_UnregisterLoader("NiScreenGeometryData");
    NiStream_UnregisterLoader("NiScreenPolygon");
    NiStream_UnregisterLoader("NiScreenSpaceCamera");
    NiAlphaProperty_SDMShutdown();
    NiFogProperty_SDMShutdown();
    NiShadeProperty_SDMShutdown();
    NiStream_SDMShutdown();
    NiPoint3_SDMShutdown();
    NiTAbstractPoolAllocator_SDMShutdown();
    NiTAbstractPoolAllocatorSingleThread_SDMShutdown();
    BSPointerAllocator_SDMShutdown();
    BSPointerAllocatorSingleThread_SDMShutdown();
}
}   // namespace f4m_141bc6310

// @f4 0x141bc6690
// NiTAbstractPoolAllocator<unsigned __int64>::_SDMShutdown   nitabstractpoolallocator.inl:78
namespace f4m_141bc66a0 {
// Shuts down the pool allocator of 64-bit elements: every block in its block list goes back to the main heap, then
// the free list and the block list are emptied.
// Names from the PDB (src: PDB 1.10.155): NiTAbstractPoolAllocator with _SDMShutdown, AllocNode and its members, the
// static members ms_pkBlockHeader and ms_pkFreeMem (in comments; the globals keep their placeholders),
// MemoryManager::UpdateInitState (in a comment). MemoryManager::Deallocate is bound by name. The allocator is a private
// stand-in until include/ has it.

extern MemoryManager DAT_1438cc980;   // the main heap
extern int32_t DAT_1438cce00;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);   // MemoryManager::UpdateInitState (src: PDB 1.10.155)

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: PDB 1.10.155 (class, member and function names)
template <class T>
class NiTAbstractPoolAllocator
{
public:
    class AllocNode
    {
    public:
        AllocNode* m_pkNext;
        void*      m_pkData;
        T          m_element;
    };

    static void _SDMShutdown();
};

extern NiTAbstractPoolAllocator<uint64_t>::AllocNode* NiTAbstractPoolAllocator_ms_pkBlockHeader;   // ms_pkBlockHeader (src: PDB 1.10.155)
extern NiTAbstractPoolAllocator<uint64_t>::AllocNode* NiTAbstractPoolAllocator_ms_pkFreeMem;   // ms_pkFreeMem (src: PDB 1.10.155)

template <>
void NiTAbstractPoolAllocator<uint64_t>::_SDMShutdown()
{
    AllocNode* block = NiTAbstractPoolAllocator_ms_pkBlockHeader;
    while (block)
    {
        AllocNode* next = block->m_pkNext;
        GetMemoryManager().Deallocate(block, false);
        block = next;
    }
    NiTAbstractPoolAllocator_ms_pkBlockHeader = 0;
    NiTAbstractPoolAllocator_ms_pkFreeMem = 0;
}
}   // namespace f4m_141bc66a0

// @f4 0x141bc6710
// NiTAbstractPoolAllocatorSingleThread<unsigned __int64>::_SDMShutdown   nitabstractpoolallocatorsinglethread.inl:65
namespace f4m_141bc6720 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct Node_141bc6720
{
    Node_141bc6720* next; // 0x00
};

extern Node_141bc6720* NiTAbstractPoolAllocatorSingleThread_ms_pkBlockHeader; // first
extern Node_141bc6720* NiTAbstractPoolAllocatorSingleThread_ms_pkFreeMem; // last

// Frees every node of the list and leaves it empty.
void NiTAbstractPoolAllocatorSingleThread_SDMShutdown()
{
    Node_141bc6720* node = NiTAbstractPoolAllocatorSingleThread_ms_pkBlockHeader;
    while (node)
    {
        Node_141bc6720* next = node->next;
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), node, false);
        node = next;
    }
    NiTAbstractPoolAllocatorSingleThread_ms_pkBlockHeader = NULL;
    NiTAbstractPoolAllocatorSingleThread_ms_pkFreeMem = NULL;
}
}   // namespace f4m_141bc6720
