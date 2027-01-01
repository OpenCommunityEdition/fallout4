#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a02f40
// HUDScreenModel::~HUDScreenModel   hudscreenmodel.cpp:66
namespace f4m_140a02f50 {
extern "C" void* DAT_142d13550;
extern "C" void* DAT_142d13308;
extern "C" void* DAT_145a600f8;
extern "C" void* DAT_1458cd0a0;
extern "C" void* DAT_145a60168;
extern "C" void BSTEventSource_UnregisterSink(void* source, void* sink);
extern "C" void* Interface3D_Renderer_GetByName(void* name);
extern "C" void Interface3D_Renderer_Release(void* renderer);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push(void* queue, void* entry);
extern "C" void BSFixedString_dtor(void* str);

// src: PC_PDB_2019 0x140a02f50
void HUDScreenModel_dtor(void* self)
{
    *(void**)self = &DAT_142d13550;

    void* source = DAT_145a600f8;
    if (source)
        BSTEventSource_UnregisterSink((char*)source + 0x10, self);

    void* name = (char*)self + 0x10;
    void* renderer = Interface3D_Renderer_GetByName(name);
    if (renderer)
        Interface3D_Renderer_Release(renderer);

    void* entry = *(void**)((char*)self + 0x18);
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
    *(void**)self = &DAT_142d13308;
    DAT_145a60168 = 0;
}
}   // namespace f4m_140a02f50

// @f4 0x140a03010
// HUDScreenModel::ProcessEvent   hudscreenmodel.cpp:76
namespace f4m_140a03020 {
struct HUDItem;
struct HUDItemTable;

extern HUDItemTable* DAT_1458d0898;

HUDItem* Interface3D_Renderer_GetByName(HUDItemTable* table);
bool UI_CustomRendererHasQuads(HUDItemTable* table, HUDItemTable* screenData);
void Interface3D_Renderer_Enable(HUDItem* item, bool value);
void Interface3D_Renderer_Disable(HUDItem* item);

struct HUDItem {
    uint8_t padding[0x4c];
    bool enabled;
};

struct HUDItemTable {
};

struct HUDScreenModel {
    uint8_t padding[0x10];
    HUDItemTable data;
};

// HUDScreenModel virtual function slot 1: refresh the highlighted item state.
int HUDScreenModel_ProcessEvent(HUDScreenModel* self)
{
    HUDItemTable* data = &self->data;
    HUDItem* item = Interface3D_Renderer_GetByName(data);
    if (item == nullptr)
        return 0;
    bool state = UI_CustomRendererHasQuads(DAT_1458d0898, data);
    if (state == item->enabled)
        return 0;
    if (state)
        Interface3D_Renderer_Enable(item, false);
    else
        Interface3D_Renderer_Disable(item);
    return 0;
}
}   // namespace f4m_140a03020

// @f4 0x140a03090
// HUDScreenModel::InitModel   hudscreenmodel.cpp:99
namespace f4m_140a030a0 {
struct HUDScreenModel;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct HUDScreenModel
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0x7];
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x20];
    Object3* m20;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object4* vf4();
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0x54];
    float m60;
    float m64;
    float m68;
};

struct Object5
{
    uint8_t pad0[0x48];
    float m48;
    uint8_t pad4c[0x7];
    unsigned char m53;
};

struct StackObj20
{
    float m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    int m18;
};

extern "C" float DAT_14375abe8;
extern "C" float DAT_14375ac00;
extern "C" float DAT_14375ac18;
extern "C" float DAT_143782628;
extern "C" void* DAT_14375aba0;
extern "C" void* DAT_14375abb8;
extern "C" void* DAT_14375abd0;
extern "C" Object5* Interface3D_Renderer_GetByName(void*);
extern "C" void Interface3D_Renderer_MainScreen_SetBackgroundMode(Object5*, int);
extern "C" void Interface3D_Renderer_MainScreen_SetScreenAttached3D(Object5*, Object4*);
extern "C" void Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(Object5*, void*, void*);
extern "C" void Interface3D_Renderer_Offscreen_SetRenderTargetSize(Object5*, int);
extern "C" void Interface3D_Renderer_Offscreen_SetDisplayMode(Object5*, int, int, void*);
extern "C" void Interface3D_Renderer_Offscreen_SetPostEffect(Object5*, int);
extern "C" void NiAVObject_Update(Object4*, void*);

void HUDScreenModel_InitModel(HUDScreenModel* apThis)
{
    StackObj20 data;
    Object4* result = (Object4*)apThis->m18->m20->vf4();
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m8);
    }
    float value0 = DAT_14375abe8;
    float value1 = DAT_14375ac00;
    float value2 = DAT_14375ac18;
    result->m60 = value0;
    result->m64 = value1;
    result->m68 = value2;
    data.m8 = 0;
    data.m10 = 0;
    data.m18 = 0;
    data.m0 = 0.0f;
    NiAVObject_Update(result, &data);
    Object5* renderer = Interface3D_Renderer_GetByName(&apThis->m10);
    Interface3D_Renderer_MainScreen_SetScreenAttached3D(renderer, result);
    Interface3D_Renderer_Offscreen_SetDisplayMode(renderer, 2, 0, DAT_14375abb8);
    Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(renderer, DAT_14375aba0, DAT_14375abd0);
    Interface3D_Renderer_Offscreen_SetPostEffect(renderer, 2);
    renderer->m53 = 1;
    Interface3D_Renderer_MainScreen_SetBackgroundMode(renderer, 0);
    renderer->m48 = DAT_143782628;
    Interface3D_Renderer_Offscreen_SetRenderTargetSize(renderer, 1);
    long count0 = _InterlockedDecrement((long*)&result->m8);
    if (count0 == 0)
    {
        result->vf1();
    }
}
}   // namespace f4m_140a030a0

// @f4 0x140a03240
// HUDScreenModel::`scalar deleting destructor'
namespace f4m_140a03250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HUDScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDScreenModel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HUDScreenModel_dtor(apArg1, apArg2);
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
}   // namespace f4m_140a03250
