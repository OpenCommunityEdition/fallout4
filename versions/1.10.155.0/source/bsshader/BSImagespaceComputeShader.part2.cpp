#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1428d9160
// BSImagespaceComputeShader::BSImagespaceComputeShader   bsimagespacecomputeshader.cpp:7
namespace f4m_1428d9170 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
	char pad120[0x98];
	unsigned char u1b8;
};
extern void* DAT_14309e418[];
void BSImagespaceShader_ctor(Object* apThis);
extern void* DAT_14309e4b0[];
extern void* DAT_14309e4c8[];

Object* BSImagespaceComputeShader_ctor(Object* apThis)
{
	BSImagespaceShader_ctor(apThis);
	apThis->pVtable = DAT_14309e418;
	apThis->u1b8 = 1;
	apThis->pVtable10 = DAT_14309e4b0;
	apThis->pVtable118 = DAT_14309e4c8;
	return apThis;
}
}   // namespace f4m_1428d9170

// @f4 0x1428d91b0
// BSImagespaceComputeShader::~BSImagespaceComputeShader   bsimagespacecomputeshader.cpp:13
namespace f4m_1428d91c0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
};
extern void* DAT_14309e418[];
extern void* DAT_14309e4b0[];
extern void* DAT_14309e4c8[];
void BSImagespaceShader_dtor(Object* apThis);

void BSImagespaceComputeShader_dtor(Object* apThis)
{
	apThis->pVtable = DAT_14309e418;
	apThis->pVtable10 = DAT_14309e4b0;
	apThis->pVtable118 = DAT_14309e4c8;
	BSImagespaceShader_dtor(apThis);
}
}   // namespace f4m_1428d91c0

// @f4 0x1428d91f0
// BSImagespaceComputeShader::`scalar deleting destructor'
namespace f4m_1428d9200 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSImagespaceComputeShader (src: RTTI)
struct BSImagespaceComputeShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
    char unknown18[0x100];
    const void* const* vtableImageSpaceEffect;
};

// src: RTTI vtable ??_7BSImagespaceComputeShader@@6B@
extern const void* const DAT_14309e418[];
// src: RTTI vtable ??_7BSImagespaceComputeShader@@6BBSReloadShaderI@@@
extern const void* const DAT_14309e4b0[];
// src: RTTI vtable ??_7BSImagespaceComputeShader@@6BImageSpaceEffect@@@
extern const void* const DAT_14309e4c8[];
void BSImagespaceShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSImagespaceComputeShader vtable)
BSImagespaceComputeShader* BSImagespaceComputeShader_ScalarDeletingDestructor(BSImagespaceComputeShader* object, uint32_t flags)
{
    object->vtable = DAT_14309e418;
    object->vtableBSReloadShaderI = DAT_14309e4b0;
    object->vtableImageSpaceEffect = DAT_14309e4c8;
    BSImagespaceShader_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1428d9200
