#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x140a01e50
// FlatScreenModel::~FlatScreenModel   flatscreenmodel.cpp:66
namespace f4m_140a01e60 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void* DAT_142d13320;
extern "C" void* DAT_142d13308;
extern "C" void* DAT_145a600f8;
extern "C" void* DAT_1458cd0a0;
extern "C" void* DAT_145a600f0;
extern "C" void BSTEventSource_UnregisterSink(void* source, void* sink);
extern "C" void* Interface3D_Renderer_GetByName(void* name);
extern "C" void Interface3D_Renderer_Release(void* renderer);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push(void* queue, void* entry);
extern "C" void BSFixedString_dtor(void* str);

// src: PC_PDB_2019 0x140a02f50
struct FlatScreenModel
{
    ~FlatScreenModel();
};

// src: PC_PDB_2019 0x140a01e60
FlatScreenModel::~FlatScreenModel()
{
    *(void**)this = &DAT_142d13320;

    void* source = DAT_145a600f8;
    if (source)
        BSTEventSource_UnregisterSink((char*)source + 0x10, this);

    void* name = (char*)this + 0x10;
    void* renderer = Interface3D_Renderer_GetByName(name);
    if (renderer)
        Interface3D_Renderer_Release(renderer);

    void* entry = *(void**)((char*)this + 0x18);
    if (entry) {
        void* db = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            uint32_t current = *(uint32_t*)((char*)db + 0x8b700);
            const uint32_t* pCurrent = &current;
            const uint32_t& previous = *pCurrent + 0x1ff;
            void* queue = (char*)db + 0x88700 + (size_t)(previous % 0x200) * 24;
            BSResource_EntryQueue_Push(queue, entry);
        }
    }

    BSFixedString_dtor(name);
    *(void**)this = &DAT_142d13308;
    DAT_145a600f0 = 0;
}
}   // namespace f4m_140a01e60

// @f4 0x140a027a0
// FlatScreenModel::`scalar deleting destructor'
namespace f4m_140a027b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FlatScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FlatScreenModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    FlatScreenModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a027b0

// @f4 0x142a77840
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142a77850 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a77850()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a77850
