#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1429bc350
// Workshop::`dynamic initializer for 'hCurrentPowerConnection''   workshop.cpp:4506
namespace f4m_1429bc360 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hCurrentPowerConnection;

void Workshop_init_hCurrentPowerConnection()
{
	Workshop_hCurrentPowerConnection = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc360

// @f4 0x1429bc360
// Workshop::`dynamic initializer for 'hCurrentSettledRef''   workshop.cpp:4488
namespace f4m_1429bc370 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hCurrentSettledRef;

void Workshop_init_hCurrentSettledRef()
{
	Workshop_hCurrentSettledRef = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc370

// @f4 0x1429bc370
// Workshop::`dynamic initializer for 'hCurrentWorkshop''   workshop.cpp:4514
namespace f4m_1429bc380 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hCurrentWorkshop;

void Workshop_init_hCurrentWorkshop()
{
	Workshop_hCurrentWorkshop = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc380

// @f4 0x1429bc380
// Workshop::`dynamic initializer for 'hEditSplineConnection''   workshop.cpp:4502
namespace f4m_1429bc390 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hEditSplineConnection;

void Workshop_init_hEditSplineConnection()
{
	Workshop_hEditSplineConnection = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc390

// @f4 0x1429bc390
// Workshop::`dynamic initializer for 'hFirstPowerConnection''   workshop.cpp:4510
namespace f4m_1429bc3a0 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hFirstPowerConnection;

void Workshop_init_hFirstPowerConnection()
{
	Workshop_hFirstPowerConnection = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc3a0

// @f4 0x1429bc3a0
// Workshop::`dynamic initializer for 'hLastPlacedSplineMarker''   workshop.cpp:4498
namespace f4m_1429bc3b0 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hLastPlacedSplineMarker;

void Workshop_init_hLastPlacedSplineMarker()
{
	Workshop_hLastPlacedSplineMarker = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc3b0

// @f4 0x1429bc3b0
// Workshop::`dynamic initializer for 'hLastWorkshop''   workshop.cpp:4515
namespace f4m_1429bc3c0 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hLastWorkshop;

void Workshop_init_hLastWorkshop()
{
	Workshop_hLastWorkshop = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc3c0

// @f4 0x1429bc3c0
// Workshop::`dynamic initializer for 'hPlacementItem''   workshop.cpp:4485
namespace f4m_1429bc3d0 {
extern int BSUntypedPointerHandle_hNull;
extern int Workshop_hPlacementItem;

void Workshop_init_hPlacementItem()
{
	Workshop_hPlacementItem = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc3d0

// @f4 0x1429bc3d0
// PowerUtils::`dynamic initializer for 'hSparksRefr''   workshop.cpp:1896
namespace f4m_1429bc3e0 {
extern int BSUntypedPointerHandle_hNull;
extern int PowerUtils_hSparksRefr;

void PowerUtils_init_hSparksRefr()
{
	PowerUtils_hSparksRefr = BSUntypedPointerHandle_hNull;
}
}   // namespace f4m_1429bc3e0

// @f4 0x1429bc3e0
// Workshop::`dynamic initializer for 'kLastGroundInfo''   workshop.cpp:10978
namespace f4m_1429bc3f0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase);                 // BSTArrayBase::BSTArrayBase
void Workshop_destroy_kLastGroundInfo();                                     // atexit destructor for kLastGroundInfo
int atexit_f(void (*apFunc)());                      // atexit

// Workshop's last ground info (layout from the initializer; member names are descriptive guesses).
struct WorkshopGroundInfo {
    BSTArrayHeapAllocator kHitsData;    // 0x00
    BSTArrayBase kHits;                 // 0x10
    uint32_t uiPad14;
    uint64_t uiReserved18;
    uint64_t uiReserved20;
    void* pGroundRef;                   // 0x28
    void* pGroundObject;                // 0x30
    float fMinX;                        // 0x38
    float fMinY;                        // 0x3c
    __declspec(align(16)) float fBoundMinX;   // 0x40
    float fBoundMinY;                   // 0x44
    float fBoundMinZ;                   // 0x48
    float fBoundMinW;                   // 0x4c
    uint32_t uiCellX;                   // 0x50
    uint32_t uiCellY;                   // 0x54
    uint32_t uiValid;                   // 0x58
};

extern WorkshopGroundInfo Workshop_kLastGroundInfo;   // Workshop::kLastGroundInfo

// src: PC_PDB_2019 0x1429bc3f0 (Workshop::`dynamic initializer for 'kLastGroundInfo'')
void Workshop_init_kLastGroundInfo()
{
    BSTArrayHeapAllocator_ctor(&Workshop_kLastGroundInfo.kHitsData);
    BSTArrayBase_ctor(&Workshop_kLastGroundInfo.kHits);
    Workshop_kLastGroundInfo.pGroundRef = 0;
    Workshop_kLastGroundInfo.pGroundObject = 0;
    Workshop_kLastGroundInfo.fMinX = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fMinY = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fBoundMinX = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fBoundMinY = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fBoundMinZ = 0.0f;
    Workshop_kLastGroundInfo.fBoundMinW = 0.0f;
    Workshop_kLastGroundInfo.uiCellX = 0x7fffffff;
    Workshop_kLastGroundInfo.uiCellY = 0x7fffffff;
    Workshop_kLastGroundInfo.uiValid = 1;
    atexit_f(Workshop_destroy_kLastGroundInfo);
}
}   // namespace f4m_1429bc3f0

// @f4 0x1429bc460
// Workshop::`dynamic initializer for 'kReferenceEventSink''   workshop.cpp:12038
namespace f4m_1429bc470 {
void Workshop_destroy_kReferenceEventSink();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object kReferenceEventSink_f is statically initialised with the Workshop::WorkshopReferenceEventSink vtable)
// Registers the exit-time destructor of that Workshop::WorkshopReferenceEventSink object.
int RegisterExitDestructor_Workshop_WorkshopReferenceEventSink()
{
    return atexit_f(Workshop_destroy_kReferenceEventSink);
}
}   // namespace f4m_1429bc470

// @f4 0x1429bc470
// Workshop::`dynamic initializer for 'ppAssignmentCategoryActorValueFormsA''   workshop.cpp:11518
namespace f4m_1429bc480 {
struct Entry { char unknown000[0x38]; };
struct Globals { char unknown000[0x358]; void* first; char unknown360[8]; void* second; };
Globals* BSTSingletonImplicit_QInstance();
struct Table { void* first; void* second; Entry* entries[9]; };
extern Table DAT_1458e0a28;
extern Entry Workshop_WorkshopResourceProvisionerAVObject[8];

// src: PC_PDB_2019 0x1429bc480
void Workshop_init_ppAssignmentCategoryActorValueFormsA()
{
    DAT_1458e0a28.first = BSTSingletonImplicit_QInstance()->first;
    DAT_1458e0a28.second = BSTSingletonImplicit_QInstance()->second;
    for (int32_t i = 0; i < 8; ++i)
        DAT_1458e0a28.entries[i] = &Workshop_WorkshopResourceProvisionerAVObject[i];
    memset(&DAT_1458e0a28.entries[8], 0, sizeof(Entry*));
}
}   // namespace f4m_1429bc480

// @f4 0x1429bcf40
// Workshop::`dynamic initializer for 'spInputLayer''   workshop.cpp:176
namespace f4m_1429bcf50 {
void Workshop_destroy_spInputLayer();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void Workshop_init_spInputLayer()
{
    atexit_f(Workshop_destroy_spInputLayer);
}
}   // namespace f4m_1429bcf50

// @f4 0x1429bcf50
// Workshop::`anonymous namespace'::`dynamic initializer for 'spSharedScrappableNPSystemData''   workshop.cpp:12042
namespace f4m_1429bcf60 {
void Workshop_destroy_spSharedScrappableNPSystemData();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void Workshop_init_spSharedScrappableNPSystemData()
{
    atexit_f(Workshop_destroy_spSharedScrappableNPSystemData);
}
}   // namespace f4m_1429bcf60
