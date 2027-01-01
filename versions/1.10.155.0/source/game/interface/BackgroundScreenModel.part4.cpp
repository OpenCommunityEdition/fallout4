#include "f4_common.h"
#include <intrin.h>

// @f4 0x1409e5940
// BackgroundScreenModel::BackgroundScreenModel   backgroundscreenmodel.cpp:36
namespace f4m_1409e5950 {
struct Screen_1409e5950
{
    char pad00[8];
    void* model;                    // 0x08
    void* second;                   // 0x10
    void* third;                    // 0x18
    uint8_t flag;                   // 0x20
};

struct Node_1409e5950
{
    char pad00[0x4e];
    uint8_t flag;                   // 0x4e
};

struct LoadOptions_1409e5950
{
    void* parent;
    uint8_t a : 1;
    uint8_t b : 1;
    uint8_t c : 1;
    uint8_t d : 1;
    uint8_t e : 1;
    uint8_t f : 1;
};

extern Screen_1409e5950* DAT_145a5f890;
extern const char DAT_142d119d8[];

void* InterfaceStrings_QBackgroundScreenModel();
Node_1409e5950* Interface3D_Renderer_Create(void* manager, int id, float scale, bool flag);
void NiTexture_SetAllowDegrade(bool flag);
void BSModelDB_Demand(const char* path, void** out, LoadOptions_1409e5950* options);
void BackgroundScreenModel_InitModels(Screen_1409e5950* self);

Screen_1409e5950* BackgroundScreenModel_ctor(Screen_1409e5950* self)
{
    DAT_145a5f890 = self;
    self->model = 0;
    self->second = 0;
    self->third = 0;
    self->flag = 0;
    Node_1409e5950* node = Interface3D_Renderer_Create(InterfaceStrings_QBackgroundScreenModel(), 13, 0.0f, true);
    node->flag = 0;
    LoadOptions_1409e5950 options;
    options.parent = 0;
    options.a = 1;
    options.b = 0;
    options.c = 1;
    options.d = 1;
    options.e = 1;
    options.f = 1;
    NiTexture_SetAllowDegrade(false);
    BSModelDB_Demand("Interface/Objects/LoadScreen/LoadScreen02.nif", &self->model, &options);
    BSModelDB_Demand(DAT_142d119d8, &self->second, &options);
    BackgroundScreenModel_InitModels(self);
    NiTexture_SetAllowDegrade(true);
    return self;
}
}   // namespace f4m_1409e5950

// @f4 0x1409e5a00
// BackgroundScreenModel::~BackgroundScreenModel   backgroundscreenmodel.cpp:54
namespace f4m_1409e5a10 {
struct BSFixedString;

struct NiNode
{
    virtual ~NiNode();
    virtual void DeleteThis();
    volatile long refCount;
};

struct ModelEntry
{
    void* data;
};

struct ReleaseBucket
{
    ModelEntry* entries[3];
};

struct ModelEntryDB
{
    unsigned char pad[0x88700];
    ReleaseBucket buckets[512];
    volatile uint32_t uiStep;
};

struct BackgroundScreenModel
{
    void* singleton;
    ModelEntry* hModel;
    ModelEntry* hModelTranslucent;
    NiNode* spNode;
    bool bShowing;
    ~BackgroundScreenModel();
};

extern "C" const BSFixedString& InterfaceStrings_QBackgroundScreenModel(void);
extern "C" void* Interface3D_Renderer_GetByName(const BSFixedString& name);
extern "C" void Interface3D_Renderer_Release(void* renderer);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(ModelEntry* entry);
extern "C" void BSResource_EntryQueue_Push(ReleaseBucket* bucket, ModelEntry* entry);

extern "C" ModelEntryDB* DAT_1458cd0a0;
extern "C" BackgroundScreenModel* DAT_145a5f890;

// src: PC_PDB_2019 0x1409e5a10
BackgroundScreenModel::~BackgroundScreenModel()
{
    void* renderer = Interface3D_Renderer_GetByName(InterfaceStrings_QBackgroundScreenModel());
    if (renderer != nullptr)
        Interface3D_Renderer_Release(renderer);

    NiNode* node = spNode;
    if (node != nullptr)
    {
        uint32_t newRefCount = _InterlockedDecrement(&node->refCount);
        if (newRefCount == 0)
            node->DeleteThis();
    }

    ModelEntry* entry = hModelTranslucent;
    if (entry != nullptr)
    {
        ModelEntryDB* db = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            uint32_t index = db->uiStep + 511;
            index &= 511;
            BSResource_EntryQueue_Push(&db->buckets[index], entry);
        }
    }

    entry = hModel;
    if (entry != nullptr)
    {
        ModelEntryDB* db = DAT_1458cd0a0;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            uint32_t index = db->uiStep + 511;
            index &= 511;
            BSResource_EntryQueue_Push(&db->buckets[index], entry);
        }
    }

    DAT_145a5f890 = nullptr;
}
}   // namespace f4m_1409e5a10

// @f4 0x142a754f0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142a75500 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a75500()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a75500
