#include "f4_common.h"


// @f4 0x14028b880
// TESRegion::GetRegionMinX   tesregion.cpp:317
namespace f4m_14028b890 {
extern float DAT_142c48d68;

float TESRegionPointList_GetMinX(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct Container
{
    uint8_t unknown000[0x28];
    Node* unknown028;
};

float TESRegion_GetRegionMinX(Container* container)
{
    float result = DAT_142c48d68;
    Node* node = container->unknown028;
    while (node && node->unknown000) {
        float value = TESRegionPointList_GetMinX(node->unknown000);
        if (value < result)
            result = value;
        node = node->unknown008;
    }
    return result;
}
}   // namespace f4m_14028b890

// @f4 0x14028b940
// TESRegion::GetRegionMinY   tesregion.cpp:357
namespace f4m_14028b950 {
extern float DAT_142c48d68;

float TESRegionPointList_GetMinY(void* object);

struct Node
{
    void* unknown000;
    Node* unknown008;
};

struct Container
{
    uint8_t unknown000[0x28];
    Node* unknown028;
};

float TESRegion_GetRegionMinY(Container* container)
{
    float result = DAT_142c48d68;
    Node* node = container->unknown028;
    while (node && node->unknown000) {
        float value = TESRegionPointList_GetMinY(node->unknown000);
        if (value < result)
            result = value;
        node = node->unknown008;
    }
    return result;
}
}   // namespace f4m_14028b950
