#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <string.h>
#include <intrin.h>
#include "Setting.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <stdlib.h>

// @f4 0x142a9f720
// `dynamic initializer for 'bAllowMergeInstancing''   main.cpp:1680
namespace f4m_142a9f730 {
// src: PC_PDB_2019 0x142a9f730: bAllowMergeInstancing. One definition, two functions: its dynamic initializer 0x142a9f730 and its atexit
// destructor 0x142bd9a60.
SettingT<INISettingCollection> bAllowMergeInstancing("bAllowMergeInstancing:Display", true);
}   // namespace f4m_142a9f730

// @f4 0x142a9f780
// `dynamic initializer for 'bAllowTextureFallback''   main.cpp:527
namespace f4m_142a9f790 {
// src: PC_PDB_2019 0x142a9f790: bAllowTextureFallback. One definition, two functions: its dynamic initializer 0x142a9f790 and its atexit
// destructor 0x142bd9aa0.
SettingT<INISettingCollection> bAllowTextureFallback("bAllowTextureFallback:General", true);
}   // namespace f4m_142a9f790

// @f4 0x142a9f7e0
// `dynamic initializer for 'bAllowYesToAll''   main.cpp:3038
namespace f4m_142a9f7f0 {
// src: PC_PDB_2019 0x142a9f7f0: bAllowYesToAll. One definition, two functions: its dynamic initializer 0x142a9f7f0 and its atexit
// destructor 0x142bd9ae0.
SettingT<INISettingCollection> bAllowYesToAll("bAllowYesToAll:MESSAGES", true);
}   // namespace f4m_142a9f7f0

// @f4 0x142a9f840
// `dynamic initializer for 'bAlwaysActive''   main.cpp:1431
namespace f4m_142a9f850 {
// src: PC_PDB_2019 0x142a9f850: bAlwaysActive. One definition, two functions: its dynamic initializer 0x142a9f850 and its atexit
// destructor 0x142bd9b20.
SettingT<INISettingCollection> bAlwaysActive("bAlwaysActive:General", false);
}   // namespace f4m_142a9f850

// @f4 0x142a9f8a0
// `dynamic initializer for 'bAutoloadDLC''   main.cpp:442
namespace f4m_142a9f8b0 {
// src: PC_PDB_2019 0x142a9f8b0: bAutoloadDLC. One definition, two functions: its dynamic initializer 0x142a9f8b0 and its atexit
// destructor 0x142bd9b60.
SettingT<INISettingCollection> bAutoloadDLC("bAutoloadDLC:General", true);
}   // namespace f4m_142a9f8b0

// @f4 0x142a9f900
// `dynamic initializer for 'bBlockMessageBoxes''   main.cpp:2894
namespace f4m_142a9f910 {
// src: PC_PDB_2019 0x142a9f910: bBlockMessageBoxes. One definition, two functions: its dynamic initializer 0x142a9f910 and its atexit
// destructor 0x142bd9ba0.
SettingT<INISettingCollection> bBlockMessageBoxes("bBlockMessageBoxes:MESSAGES", true);
}   // namespace f4m_142a9f910

// @f4 0x142a9f960
// `dynamic initializer for 'bBuildPrimitives''   main.cpp:1706
namespace f4m_142a9f970 {
// src: PC_PDB_2019 0x142a9f970: bBuildPrimitives. One definition, two functions: its dynamic initializer 0x142a9f970 and its atexit
// destructor 0x142bd9be0.
SettingT<INISettingCollection> bBuildPrimitives("bBuildPrimitives:Display", false);
}   // namespace f4m_142a9f970

// @f4 0x142a9f9c0
// `dynamic initializer for 'bCRTMemoryChecks''   main.cpp:1433
namespace f4m_142a9f9d0 {
// src: PC_PDB_2019 0x142a9f9d0: bCRTMemoryChecks. One definition, two functions: its dynamic initializer 0x142a9f9d0 and its atexit
// destructor 0x142bd9c20.
SettingT<INISettingCollection> bCRTMemoryChecks("bCRTMemoryChecks:General", false);
}   // namespace f4m_142a9f9d0

// @f4 0x142a9fa20
// `dynamic initializer for 'bCameraPathRecord''   main.cpp:1557
namespace f4m_142a9fa30 {
// src: PC_PDB_2019 0x142a9fa30: bCameraPathRecord. One definition, two functions: its dynamic initializer 0x142a9fa30 and its atexit
// destructor 0x142bd9c60.
SettingT<INISettingCollection> bCameraPathRecord("bRecord:CameraPath", false);
}   // namespace f4m_142a9fa30

// @f4 0x142a9fa80
// `dynamic initializer for 'bCameraPathStart''   main.cpp:1556
namespace f4m_142a9fa90 {
// src: PC_PDB_2019 0x142a9fa90: bCameraPathStart. One definition, two functions: its dynamic initializer 0x142a9fa90 and its atexit
// destructor 0x142bd9ca0.
SettingT<INISettingCollection> bCameraPathStart("bStart:CameraPath", false);
}   // namespace f4m_142a9fa90

// @f4 0x142a9fae0
// `dynamic initializer for 'bChangeTimeMultSlowly''   main.cpp:1501
namespace f4m_142a9faf0 {
// src: PC_PDB_2019 0x142a9faf0: bChangeTimeMultSlowly. One definition, two functions: its dynamic initializer 0x142a9faf0 and its atexit
// destructor 0x142bd9ce0.
SettingT<INISettingCollection> bChangeTimeMultSlowly("bChangeTimeMultSlowly:General", true);
}   // namespace f4m_142a9faf0

// @f4 0x142a9fb40
// `dynamic initializer for 'bCheckRuntimeCollisions''   main.cpp:1631
namespace f4m_142a9fb50 {
// src: PC_PDB_2019 0x142a9fb50: bCheckRuntimeCollisions. One definition, two functions: its dynamic initializer 0x142a9fb50 and its atexit
// destructor 0x142bd9d20.
SettingT<INISettingCollection> bCheckRuntimeCollisions("bCheckRuntimeCollisions:Archive", false);
}   // namespace f4m_142a9fb50

// @f4 0x142a9fba0
// `dynamic initializer for 'bDisableAssertQueuing''   main.cpp:2896
namespace f4m_142a9fbb0 {
// src: PC_PDB_2019 0x142a9fbb0: bDisableAssertQueuing. One definition, two functions: its dynamic initializer 0x142a9fbb0 and its atexit
// destructor 0x142bd9d60.
SettingT<INISettingCollection> bDisableAssertQueuing("bDisableAssertQueuing:MESSAGES", true);
}   // namespace f4m_142a9fbb0

// @f4 0x142a9fc00
// `dynamic initializer for 'bDisplayBoundingVolumes''   main.cpp:1552
namespace f4m_142a9fc10 {
// src: PC_PDB_2019 0x142a9fc10: bDisplayBoundingVolumes. One definition, two functions: its dynamic initializer 0x142a9fc10 and its atexit
// destructor 0x142bd9da0.
SettingT<INISettingCollection> bDisplayBoundingVolumes("bDisplayBoundingVolumes:General", false);
}   // namespace f4m_142a9fc10

// @f4 0x142a9fc60
// `dynamic initializer for 'bDisplayLODLandINI''   main.cpp:1570
namespace f4m_142a9fc70 {
// src: PC_PDB_2019 0x142a9fc70: bDisplayLODLandINI. One definition, two functions: its dynamic initializer 0x142a9fc70 and its atexit
// destructor 0x142bd9de0.
SettingT<INISettingCollection> bDisplayLODLandINI("bDisplayLODLand:LOD", true);
}   // namespace f4m_142a9fc70

// @f4 0x142a9fcc0
// `dynamic initializer for 'bDynamicObjectQueryManager''   main.cpp:1654
namespace f4m_142a9fcd0 {
// src: PC_PDB_2019 0x142a9fcd0: bDynamicObjectQueryManager. One definition, two functions: its dynamic initializer 0x142a9fcd0 and its atexit
// destructor 0x142bd9e20.
SettingT<INISettingCollection> bDynamicObjectQueryManager("bDynamicObjectQueryManager:Display", true);
}   // namespace f4m_142a9fcd0

// @f4 0x142a9fd20
// `dynamic initializer for 'bEnableAsyncLoads''   main.cpp:1523
namespace f4m_142a9fd30 {
// src: PC_PDB_2019 0x142a9fd30: bEnableAsyncLoads. One definition, two functions: its dynamic initializer 0x142a9fd30 and its atexit
// destructor 0x142bd9e60.
SettingT<INISettingCollection> bEnableAsyncLoads("bEnableAsyncLoads:Audio", true);
}   // namespace f4m_142a9fd30

// @f4 0x142a9fd80
// `dynamic initializer for 'bEnableAudio''   main.cpp:1522
namespace f4m_142a9fd90 {
// src: PC_PDB_2019 0x142a9fd90: bEnableAudio. One definition, two functions: its dynamic initializer 0x142a9fd90 and its atexit
// destructor 0x142bd9ea0.
SettingT<INISettingCollection> bEnableAudio("bEnableAudio:Audio", true);
}   // namespace f4m_142a9fd90

// @f4 0x142a9fde0
// `dynamic initializer for 'bEnableBoundingVolumeOcclusion''   main.cpp:1553
namespace f4m_142a9fdf0 {
// src: PC_PDB_2019 0x142a9fdf0: bEnableBoundingVolumeOcclusion. One definition, two functions: its dynamic initializer 0x142a9fdf0 and its atexit
// destructor 0x142bd9ee0.
SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion("bEnableBoundingVolumeOcclusion:General", true);
}   // namespace f4m_142a9fdf0

// @f4 0x142a9fe40
// `dynamic initializer for 'bEnableFileCaching''   main.cpp:1434
namespace f4m_142a9fe50 {
// src: PC_PDB_2019 0x142a9fe50: bEnableFileCaching. One definition, two functions: its dynamic initializer 0x142a9fe50 and its atexit
// destructor 0x142bd9f20.
SettingT<INISettingCollection> bEnableFileCaching("bEnableFileCaching:General", false);
}   // namespace f4m_142a9fe50

// @f4 0x142a9fea0
// `dynamic initializer for 'bEnableFileStreamer''   main.cpp:1486
namespace f4m_142a9feb0 {
// src: PC_PDB_2019 0x142a9feb0: bEnableFileStreamer. One definition, two functions: its dynamic initializer 0x142a9feb0 and its atexit
// destructor 0x142bd9f60.
SettingT<INISettingCollection> bEnableFileStreamer("bEnableFileStreamer:General", true);
}   // namespace f4m_142a9feb0

// @f4 0x142a9ff00
// `dynamic initializer for 'bEnableLayerDebugging''   main.cpp:1711
namespace f4m_142a9ff10 {
// src: PC_PDB_2019 0x142a9ff10: bEnableLayerDebugging. One definition, two functions: its dynamic initializer 0x142a9ff10 and its atexit
// destructor 0x142bd9fa0.
SettingT<INISettingCollection> bEnableLayerDebugging("bEnableLayerDebugging:Controls", true);
}   // namespace f4m_142a9ff10

// @f4 0x142a9ff60
// `dynamic initializer for 'bInvalidateOlderFiles''   main.cpp:1640
namespace f4m_142a9ff70 {
// src: PC_PDB_2019 0x142a9ff70: bInvalidateOlderFiles. One definition, two functions: its dynamic initializer 0x142a9ff70 and its atexit
// destructor 0x142bd9fe0.
SettingT<INISettingCollection> bInvalidateOlderFiles("bInvalidateOlderFiles:Archive", false);
}   // namespace f4m_142a9ff70

// @f4 0x142a9ffc0
// `dynamic initializer for 'bLaunchVisibilityQueriesInPlayerUpdate''   main.cpp:480
namespace f4m_142a9ffd0 {
// src: PC_PDB_2019 0x142a9ffd0: bLaunchVisibilityQueriesInPlayerUpdate. One definition, two functions: its dynamic initializer 0x142a9ffd0 and its atexit
// destructor 0x142bda020.
SettingT<INISettingCollection> bLaunchVisibilityQueriesInPlayerUpdate("bLaunchVisibilityQueriesInPlayerUpdate:General", true);
}   // namespace f4m_142a9ffd0

// @f4 0x142aa0020
// `dynamic initializer for 'bLoadMarkers''   main.cpp:1702
namespace f4m_142aa0030 {
// src: PC_PDB_2019 0x142aa0030: bLoadMarkers. One definition, two functions: its dynamic initializer 0x142aa0030 and its atexit
// destructor 0x142bda060.
SettingT<INISettingCollection> bLoadMarkers("bLoadMarkers:Display", true);
}   // namespace f4m_142aa0030

// @f4 0x142aa0080
// `dynamic initializer for 'bMergeInstancingOnAllCombinedMeshes''   main.cpp:1681
namespace f4m_142aa0090 {
// src: PC_PDB_2019 0x142aa0090: bMergeInstancingOnAllCombinedMeshes. One definition, two functions: its dynamic initializer 0x142aa0090 and its atexit
// destructor 0x142bda0a0.
SettingT<INISettingCollection> bMergeInstancingOnAllCombinedMeshes("bMergeInstancingOnAllCombinedMeshes:Display", false);
}   // namespace f4m_142aa0090

// @f4 0x142aa00e0
// `dynamic initializer for 'bMultiThreadedAccumulation''   main.cpp:1655
namespace f4m_142aa00f0 {
// src: PC_PDB_2019 0x142aa00f0: bMultiThreadedAccumulation. One definition, two functions: its dynamic initializer 0x142aa00f0 and its atexit
// destructor 0x142bda0e0.
SettingT<INISettingCollection> bMultiThreadedAccumulation("bMultiThreadedAccumulation:Display", true);
}   // namespace f4m_142aa00f0

// @f4 0x142aa0140
// `dynamic initializer for 'bMultiThreadedRendering''   main.cpp:1649
namespace f4m_142aa0150 {
// src: PC_PDB_2019 0x142aa0150: bMultiThreadedRendering. One definition, two functions: its dynamic initializer 0x142aa0150 and its atexit
// destructor 0x142bda120.
SettingT<INISettingCollection> bMultiThreadedRendering("bMultiThreadedRendering:Display", false);
}   // namespace f4m_142aa0150

// @f4 0x142aa01a0
// `dynamic initializer for 'bMultiThreadedRenderingDFL''   main.cpp:1650
namespace f4m_142aa01b0 {
// src: PC_PDB_2019 0x142aa01b0: bMultiThreadedRenderingDFL. One definition, two functions: its dynamic initializer 0x142aa01b0 and its atexit
// destructor 0x142bda160.
SettingT<INISettingCollection> bMultiThreadedRenderingDFL("bMultiThreadedRenderingDFL:Display", false);
}   // namespace f4m_142aa01b0

// @f4 0x142aa0200
// `dynamic initializer for 'bMultiThreadedRenderingFWD''   main.cpp:1651
namespace f4m_142aa0210 {
// src: PC_PDB_2019 0x142aa0210: bMultiThreadedRenderingFWD. One definition, two functions: its dynamic initializer 0x142aa0210 and its atexit
// destructor 0x142bda1a0.
SettingT<INISettingCollection> bMultiThreadedRenderingFWD("bMultiThreadedRenderingFWD:Display", false);
}   // namespace f4m_142aa0210

// @f4 0x142aa0260
// `dynamic initializer for 'bMultiThreadedRenderingPPLD''   main.cpp:1653
namespace f4m_142aa0270 {
// src: PC_PDB_2019 0x142aa0270: bMultiThreadedRenderingPPLD. One definition, two functions: its dynamic initializer 0x142aa0270 and its atexit
// destructor 0x142bda1e0.
SettingT<INISettingCollection> bMultiThreadedRenderingPPLD("bMultiThreadedRenderingPPLD:Display", false);
}   // namespace f4m_142aa0270

// @f4 0x142aa02c0
// `dynamic initializer for 'bMultiThreadedRenderingPPM''   main.cpp:1652
namespace f4m_142aa02d0 {
// src: PC_PDB_2019 0x142aa02d0: bMultiThreadedRenderingPPM. One definition, two functions: its dynamic initializer 0x142aa02d0 and its atexit
// destructor 0x142bda220.
SettingT<INISettingCollection> bMultiThreadedRenderingPPM("bMultiThreadedRenderingPPM:Display", false);
}   // namespace f4m_142aa02d0

// @f4 0x142aa0320
// `dynamic initializer for 'bMultiThreadedRenderingUNP''   main.cpp:1656
namespace f4m_142aa0330 {
// src: PC_PDB_2019 0x142aa0330: bMultiThreadedRenderingUNP. One definition, two functions: its dynamic initializer 0x142aa0330 and its atexit
// destructor 0x142bda260.
SettingT<INISettingCollection> bMultiThreadedRenderingUNP("bMultiThreadedRenderingUNP:Display", true);
}   // namespace f4m_142aa0330

// @f4 0x142aa0380
// `dynamic initializer for 'bPauseMenuDrawOptimization''   main.cpp:482
namespace f4m_142aa0390 {
// src: PC_PDB_2019 0x142aa0390: bPauseMenuDrawOptimization. One definition, two functions: its dynamic initializer 0x142aa0390 and its atexit
// destructor 0x142bda2a0.
SettingT<INISettingCollection> bPauseMenuDrawOptimization("bPauseMenuDrawOptimization:Display", true);
}   // namespace f4m_142aa0390

// @f4 0x142aa0440
// `dynamic initializer for 'bPipboyCompanionEnabled''   main.cpp:490
namespace f4m_142aa0450 {
// src: PC_PDB_2019 0x142aa0450: bPipboyCompanionEnabled. One definition, two functions: its dynamic initializer 0x142aa0450 and its atexit
// destructor 0x142bda320.
SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled("bPipboyCompanionEnabled:General", false);
}   // namespace f4m_142aa0450

// @f4 0x142aa04a0
// `dynamic initializer for 'bPreCullActors''   main.cpp:1565
namespace f4m_142aa04b0 {
// src: PC_PDB_2019 0x142aa04b0: bPreCullActors. One definition, two functions: its dynamic initializer 0x142aa04b0 and its atexit
// destructor 0x142bda360.
SettingT<INISettingCollection> bPreCullActors("bPreCullActors:General", true);
}   // namespace f4m_142aa04b0

// @f4 0x142aa0500
// `dynamic initializer for 'bPreloadPlayerFlyMountPathCells''   main.cpp:1673
namespace f4m_142aa0510 {
// src: PC_PDB_2019 0x142aa0510: bPreloadPlayerFlyMountPathCells. One definition, two functions: its dynamic initializer 0x142aa0510 and its atexit
// destructor 0x142bda3a0.
SettingT<INISettingCollection> bPreloadPlayerFlyMountPathCells("bPreloadPlayerFlyMountPathCells:General", true);
}   // namespace f4m_142aa0510

// @f4 0x142aa0560
// `dynamic initializer for 'bRunVTuneTest''   main.cpp:1499
namespace f4m_142aa0570 {
// src: PC_PDB_2019 0x142aa0570: bRunVTuneTest. One definition, two functions: its dynamic initializer 0x142aa0570 and its atexit
// destructor 0x142bda3e0.
SettingT<INISettingCollection> bRunVTuneTest("bRunVTuneTest:General", false);
}   // namespace f4m_142aa0570

// @f4 0x142aa05c0
// `dynamic initializer for 'bShowMarkersGame''   main.cpp:1701
namespace f4m_142aa05d0 {
// src: PC_PDB_2019 0x142aa05d0: bShowMarkersGame. One definition, two functions: its dynamic initializer 0x142aa05d0 and its atexit
// destructor 0x142bda420.
SettingT<INISettingCollection> bShowMarkersGame("bShowMarkers:Display", false);
}   // namespace f4m_142aa05d0

// @f4 0x142aa0620
// `dynamic initializer for 'bSkipStreamInstall''   main.cpp:457
namespace f4m_142aa0630 {
// src: PC_PDB_2019 0x142aa0630: bSkipStreamInstall. One definition, two functions: its dynamic initializer 0x142aa0630 and its atexit
// destructor 0x142bda460.
SettingT<INISettingCollection> bSkipStreamInstall("bSkipStreamInstall:StreamInstall", true);
}   // namespace f4m_142aa0630

// @f4 0x142aa0680
// `dynamic initializer for 'bUseArchives''   main.cpp:1430
namespace f4m_142aa0690 {
// src: PC_PDB_2019 0x142aa0690: bUseArchives. One definition, two functions: its dynamic initializer 0x142aa0690 and its atexit
// destructor 0x142bda4a0.
SettingT<INISettingCollection> bUseArchives("bUseArchives:Archive", true);
}   // namespace f4m_142aa0690

// @f4 0x142aa06e0
// `dynamic initializer for 'bUseBackgroundFileLoader''   main.cpp:1597
namespace f4m_142aa06f0 {
// src: PC_PDB_2019 0x142aa06f0: bUseBackgroundFileLoader. One definition, two functions: its dynamic initializer 0x142aa06f0 and its atexit
// destructor 0x142bda4e0.
SettingT<INISettingCollection> bUseBackgroundFileLoader("bUseBackgroundFileLoader:BackgroundLoad", false);
}   // namespace f4m_142aa06f0

// @f4 0x142aa0740
// `dynamic initializer for 'bUseHardDriveCache''   main.cpp:1564
namespace f4m_142aa0750 {
// src: PC_PDB_2019 0x142aa0750: bUseHardDriveCache. One definition, two functions: its dynamic initializer 0x142aa0750 and its atexit
// destructor 0x142bda520.
SettingT<INISettingCollection> bUseHardDriveCache("bUseHardDriveCache:General", false);
}   // namespace f4m_142aa0750

// @f4 0x142aa07a0
// `dynamic initializer for 'bUsePlayerFlyMountCellNextCellQueue''   main.cpp:1670
namespace f4m_142aa07b0 {
// src: PC_PDB_2019 0x142aa07b0: bUsePlayerFlyMountCellNextCellQueue. One definition, two functions: its dynamic initializer 0x142aa07b0 and its atexit
// destructor 0x142bda560.
SettingT<INISettingCollection> bUsePlayerFlyMountCellNextCellQueue("bUsePlayerFlyMountCellNextCellQueue:General", true);
}   // namespace f4m_142aa07b0

// @f4 0x142aa0800
// `dynamic initializer for 'bUsePlayerFlyMountCellUpdateCustomGridCenter''   main.cpp:1671
namespace f4m_142aa0810 {
// src: PC_PDB_2019 0x142aa0810: bUsePlayerFlyMountCellUpdateCustomGridCenter. One definition, two functions: its dynamic initializer 0x142aa0810 and its atexit
// destructor 0x142bda5a0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateCustomGridCenter("bUsePlayerFlyMountCellUpdateCustomGridCenter:General", true);
}   // namespace f4m_142aa0810

// @f4 0x142aa0860
// `dynamic initializer for 'bUsePlayerFlyMountCellUpdateLogic''   main.cpp:1669
namespace f4m_142aa0870 {
// src: PC_PDB_2019 0x142aa0870: bUsePlayerFlyMountCellUpdateLogic. One definition, two functions: its dynamic initializer 0x142aa0870 and its atexit
// destructor 0x142bda5e0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateLogic("bUsePlayerFlyMountCellUpdateLogic:General", true);
}   // namespace f4m_142aa0870

// @f4 0x142aa08c0
// `dynamic initializer for 'bUsePlayerFlyMountSpeedScale''   main.cpp:1676
namespace f4m_142aa08d0 {
// src: PC_PDB_2019 0x142aa08d0: bUsePlayerFlyMountSpeedScale. One definition, two functions: its dynamic initializer 0x142aa08d0 and its atexit
// destructor 0x142bda620.
SettingT<INISettingCollection> bUsePlayerFlyMountSpeedScale("bUsePlayerFlyMountSpeedScale:General", true);
}   // namespace f4m_142aa08d0

// @f4 0x142aa0920
// `dynamic initializer for 'bUseSunbeams''   main.cpp:1692
namespace f4m_142aa0930 {
// src: PC_PDB_2019 0x142aa0930: bUseSunbeams. One definition, two functions: its dynamic initializer 0x142aa0930 and its atexit
// destructor 0x142bda660.
SettingT<INISettingCollection> bUseSunbeams("bUseSunbeams:Display", false);
}   // namespace f4m_142aa0930

// @f4 0x142aa0980
// `dynamic initializer for 'bUseThreadedMorpher''   main.cpp:1504
namespace f4m_142aa0990 {
// src: PC_PDB_2019 0x142aa0990: bUseThreadedMorpher. One definition, two functions: its dynamic initializer 0x142aa0990 and its atexit
// destructor 0x142bda6a0.
SettingT<INISettingCollection> bUseThreadedMorpher("bUseThreadedMorpher:General", false);
}   // namespace f4m_142aa0990

// @f4 0x142aa09e0
// `dynamic initializer for 'bUseThreadedParticleSystem''   main.cpp:1503
namespace f4m_142aa09f0 {
// src: PC_PDB_2019 0x142aa09f0: bUseThreadedParticleSystem. One definition, two functions: its dynamic initializer 0x142aa09f0 and its atexit
// destructor 0x142bda6e0.
SettingT<INISettingCollection> bUseThreadedParticleSystem("bUseThreadedParticleSystem:General", false);
}   // namespace f4m_142aa09f0

// @f4 0x142aa0a40
// `dynamic initializer for 'bUseThreadedTempEffects''   main.cpp:1502
namespace f4m_142aa0a50 {
// src: PC_PDB_2019 0x142aa0a50: bUseThreadedTempEffects. One definition, two functions: its dynamic initializer 0x142aa0a50 and its atexit
// destructor 0x142bda720.
SettingT<INISettingCollection> bUseThreadedTempEffects("bUseThreadedTempEffects:General", true);
}   // namespace f4m_142aa0a50

// @f4 0x142aa0aa0
// `dynamic initializer for 'bUseWindowsMessageBox''   main.cpp:2895
namespace f4m_142aa0ab0 {
// src: PC_PDB_2019 0x142aa0ab0: bUseWindowsMessageBox. One definition, two functions: its dynamic initializer 0x142aa0ab0 and its atexit
// destructor 0x142bda760.
SettingT<INISettingCollection> bUseWindowsMessageBox("bUseWindowsMessageBox:MESSAGES", false);
}   // namespace f4m_142aa0ab0

// @f4 0x142aa1740
// `dynamic initializer for 'hAsyncReadPriorityThreshold''   main.cpp:1549
namespace f4m_142aa1750 {
// src: PC_PDB_2019 0x142aa1750: hAsyncReadPriorityThreshold. One definition, two functions: its dynamic initializer 0x142aa1750 and its atexit
// destructor 0x142bdae30.
SettingT<INISettingCollection> hAsyncReadPriorityThreshold("hAsyncReadPriorityThreshold:Audio", (unsigned char)64);
}   // namespace f4m_142aa1750

// @f4 0x142aa17a0
// `dynamic initializer for 'iCameraPathFPS''   main.cpp:1560
namespace f4m_142aa17b0 {
// src: PC_PDB_2019 0x142aa17b0: iCameraPathFPS. One definition, two functions: its dynamic initializer 0x142aa17b0 and its atexit
// destructor 0x142bdae70.
SettingT<INISettingCollection> iCameraPathFPS("iFPS:CameraPath", 30);
}   // namespace f4m_142aa17b0

// @f4 0x142aa1800
// `dynamic initializer for 'iCameraPathTake''   main.cpp:1562
namespace f4m_142aa1810 {
// src: PC_PDB_2019 0x142aa1810: iCameraPathTake. One definition, two functions: its dynamic initializer 0x142aa1810 and its atexit
// destructor 0x142bdaeb0.
SettingT<INISettingCollection> iCameraPathTake("iTake:CameraPath", 0);
}   // namespace f4m_142aa1810

// @f4 0x142aa1860
// `dynamic initializer for 'iDebugTextSubPage''   main.cpp:1645
namespace f4m_142aa1870 {
// src: PC_PDB_2019 0x142aa1870: iDebugTextSubPage. One definition, two functions: its dynamic initializer 0x142aa1870 and its atexit
// destructor 0x142bdaef0.
SettingT<INISettingCollection> iDebugTextSubPage("iDebugTextSubPage:Display", 0);
}   // namespace f4m_142aa1870

// @f4 0x142aa18c0
// `dynamic initializer for 'iFPSClamp''   main.cpp:1500
namespace f4m_142aa18d0 {
// src: PC_PDB_2019 0x142aa18d0: iFPSClamp. One definition, two functions: its dynamic initializer 0x142aa18d0 and its atexit
// destructor 0x142bdaf30.
SettingT<INISettingCollection> iFPSClamp("iFPSClamp:General", 0);
}   // namespace f4m_142aa18d0

// @f4 0x142aa1980
// `dynamic initializer for 'iMaxDesiredParticles''   main.cpp:1628
namespace f4m_142aa1990 {
// src: PC_PDB_2019 0x142aa1990: iMaxDesiredParticles. One definition, two functions: its dynamic initializer 0x142aa1990 and its atexit
// destructor 0x142bdafb0.
SettingT<INIPrefSettingCollection> iMaxDesiredParticles("iMaxDesired:Particles", 750);
}   // namespace f4m_142aa1990

// @f4 0x142aa19e0
// `dynamic initializer for 'iMaxJobThreads''   main.cpp:518
namespace f4m_142aa19f0 {
// src: PC_PDB_2019 0x142aa19f0: iMaxJobThreads. One definition, two functions: its dynamic initializer 0x142aa19f0 and its atexit
// destructor 0x142bdaff0.
SettingT<INISettingCollection> iMaxJobThreads("iMaxJobThreads:General", 32);
}   // namespace f4m_142aa19f0

// @f4 0x142aa1a40
// `dynamic initializer for 'iMultiplexDecompressionBufferSize''   main.cpp:1716
namespace f4m_142aa1a50 {
// src: PC_PDB_2019 0x142aa1a50: iMultiplexDecompressionBufferSize. One definition, two functions: its dynamic initializer 0x142aa1a50 and its atexit
// destructor 0x142bdb030.
SettingT<INISettingCollection> iMultiplexDecompressionBufferSize("iMultiplexDecompressionBufferSize:Archive", 65536);
}   // namespace f4m_142aa1a50

// @f4 0x142aa1aa0
// `dynamic initializer for 'iPlayerFlyMountHighQueuedRefCount''   main.cpp:1677
namespace f4m_142aa1ab0 {
// src: PC_PDB_2019 0x142aa1ab0: iPlayerFlyMountHighQueuedRefCount. One definition, two functions: its dynamic initializer 0x142aa1ab0 and its atexit
// destructor 0x142bdb070.
SettingT<INISettingCollection> iPlayerFlyMountHighQueuedRefCount("iPlayerFlyMountHighQueuedRefCount:General", 200);
}   // namespace f4m_142aa1ab0

// @f4 0x142aa1b00
// `dynamic initializer for 'iPreloadPlayerFlyMountPathCellsGridSize''   main.cpp:1674
namespace f4m_142aa1b10 {
// src: PC_PDB_2019 0x142aa1b10: iPreloadPlayerFlyMountPathCellsGridSize. One definition, two functions: its dynamic initializer 0x142aa1b10 and its atexit
// destructor 0x142bdb0b0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsGridSize("iPreloadPlayerFlyMountPathCellsGridSize:General", 3);
}   // namespace f4m_142aa1b10

// @f4 0x142aa1b60
// `dynamic initializer for 'iPreloadPlayerFlyMountPathCellsMax''   main.cpp:1675
namespace f4m_142aa1b70 {
// src: PC_PDB_2019 0x142aa1b70: iPreloadPlayerFlyMountPathCellsMax. One definition, two functions: its dynamic initializer 0x142aa1b70 and its atexit
// destructor 0x142bdb0f0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsMax("iPreloadPlayerFlyMountPathCellsMax:General", 6);
}   // namespace f4m_142aa1b70

// @f4 0x142aa1bc0
// `dynamic initializer for 'iRetainDirectoryStringTable''   main.cpp:1632
namespace f4m_142aa1bd0 {
// src: PC_PDB_2019 0x142aa1bd0: iRetainDirectoryStringTable. One definition, two functions: its dynamic initializer 0x142aa1bd0 and its atexit
// destructor 0x142bdb130.
SettingT<INISettingCollection> iRetainDirectoryStringTable("iRetainDirectoryStringTable:Archive", 1);
}   // namespace f4m_142aa1bd0

// @f4 0x142aa1c20
// `dynamic initializer for 'iRetainFilenameOffsetTable''   main.cpp:1634
namespace f4m_142aa1c30 {
// src: PC_PDB_2019 0x142aa1c30: iRetainFilenameOffsetTable. One definition, two functions: its dynamic initializer 0x142aa1c30 and its atexit
// destructor 0x142bdb170.
SettingT<INISettingCollection> iRetainFilenameOffsetTable("iRetainFilenameOffsetTable:Archive", 1);
}   // namespace f4m_142aa1c30

// @f4 0x142aa1c80
// `dynamic initializer for 'iRetainFilenameStringTable''   main.cpp:1633
namespace f4m_142aa1c90 {
// src: PC_PDB_2019 0x142aa1c90: iRetainFilenameStringTable. One definition, two functions: its dynamic initializer 0x142aa1c90 and its atexit
// destructor 0x142bdb1b0.
SettingT<INISettingCollection> iRetainFilenameStringTable("iRetainFilenameStringTable:Archive", 1);
}   // namespace f4m_142aa1c90

// @f4 0x142aa1cf0
// `dynamic initializer for 'pAbortText''   main.cpp:2880
namespace f4m_142aa1d00 {
// src: PC_PDB_2019 0x142aa1d00: pAbortText. One definition, two functions: its dynamic initializer 0x142aa1d00 and its atexit
// destructor 0x142bdb210.
SettingT<GameSettingCollection> pAbortText("sAbortText", "Abort");
}   // namespace f4m_142aa1d00

// @f4 0x142aa1d50
// `dynamic initializer for 'pContinueText''   main.cpp:2884
namespace f4m_142aa1d60 {
// src: PC_PDB_2019 0x142aa1d60: pContinueText. One definition, two functions: its dynamic initializer 0x142aa1d60 and its atexit
// destructor 0x142bdb250.
SettingT<GameSettingCollection> pContinueText("sContinueText", "Continue Running Executable?");
}   // namespace f4m_142aa1d60

// @f4 0x142aa1db0
// `dynamic initializer for 'pIgnoreText''   main.cpp:2882
namespace f4m_142aa1dc0 {
// src: PC_PDB_2019 0x142aa1dc0: pIgnoreText. One definition, two functions: its dynamic initializer 0x142aa1dc0 and its atexit
// destructor 0x142bdb290.
SettingT<GameSettingCollection> pIgnoreText("sIgnoreText", "Ignore");
}   // namespace f4m_142aa1dc0

// @f4 0x142aa1e10
// `dynamic initializer for 'pNoText''   main.cpp:2878
namespace f4m_142aa1e20 {
// src: PC_PDB_2019 0x142aa1e20: pNoText. One definition, two functions: its dynamic initializer 0x142aa1e20 and its atexit
// destructor 0x142bdb2d0.
SettingT<GameSettingCollection> pNoText("sNoText", "No");
}   // namespace f4m_142aa1e20

// @f4 0x142aa1e70
// `dynamic initializer for 'pOKText''   main.cpp:2883
namespace f4m_142aa1e80 {
// src: PC_PDB_2019 0x142aa1e80: pOKText. One definition, two functions: its dynamic initializer 0x142aa1e80 and its atexit
// destructor 0x142bdb310.
SettingT<GameSettingCollection> pOKText("sOKText", "OK");
}   // namespace f4m_142aa1e80

// @f4 0x142aa1ee0
// `dynamic initializer for 'pRetryText''   main.cpp:2881
namespace f4m_142aa1ef0 {
// src: PC_PDB_2019 0x142aa1ef0: pRetryText. One definition, two functions: its dynamic initializer 0x142aa1ef0 and its atexit
// destructor 0x142bdb380.
SettingT<GameSettingCollection> pRetryText("sRetryText", "Retry");
}   // namespace f4m_142aa1ef0

// @f4 0x142aa1f40
// `dynamic initializer for 'pYesText''   main.cpp:2877
namespace f4m_142aa1f50 {
// src: PC_PDB_2019 0x142aa1f50: pYesText. One definition, two functions: its dynamic initializer 0x142aa1f50 and its atexit
// destructor 0x142bdb3c0.
SettingT<GameSettingCollection> pYesText("sYesText", "Yes");
}   // namespace f4m_142aa1f50

// @f4 0x142aa1fa0
// `dynamic initializer for 'pYesToAllText''   main.cpp:2879
namespace f4m_142aa1fb0 {
// src: PC_PDB_2019 0x142aa1fb0: pYesToAllText. One definition, two functions: its dynamic initializer 0x142aa1fb0 and its atexit
// destructor 0x142bdb400.
SettingT<GameSettingCollection> pYesToAllText("sYesToAllText", "Yes to All");
}   // namespace f4m_142aa1fb0

// @f4 0x142aa2010
// `dynamic initializer for 'sArchiveInvalidationFile''   main.cpp:1635
namespace f4m_142aa2020 {
// src: PC_PDB_2019 0x142aa2020: sArchiveInvalidationFile. One definition, two functions: its dynamic initializer 0x142aa2020 and its atexit
// destructor 0x142bdb490.
SettingT<INISettingCollection> sArchiveInvalidationFile("sInvalidationFile:Archive", "ArchiveInvalidation.txt");
}   // namespace f4m_142aa2020

// @f4 0x142aa2070
// `dynamic initializer for 'sAudioAPI''   main.cpp:1519
namespace f4m_142aa2080 {
// src: PC_PDB_2019 0x142aa2080: sAudioAPI. One definition, two functions: its dynamic initializer 0x142aa2080 and its atexit
// destructor 0x142bdb4d0.
SettingT<INISettingCollection> sAudioAPI("sAudioAPI:Audio", "XAudio2");
}   // namespace f4m_142aa2080

// @f4 0x142aa2160
// `dynamic initializer for 'sCameraOffsetID''   main.cpp:1558
namespace f4m_142aa2170 {
// src: PC_PDB_2019 0x142aa2170: sCameraOffsetID. One definition, two functions: its dynamic initializer 0x142aa2170 and its atexit
// destructor 0x142bdb560.
SettingT<INISettingCollection> sCameraOffsetID("sOffsetID:CameraPath", "");
}   // namespace f4m_142aa2170

// @f4 0x142aa21c0
// `dynamic initializer for 'sCameraPathDir''   main.cpp:1561
namespace f4m_142aa21d0 {
// src: PC_PDB_2019 0x142aa21d0: sCameraPathDir. One definition, two functions: its dynamic initializer 0x142aa21d0 and its atexit
// destructor 0x142bdb5a0.
SettingT<INISettingCollection> sCameraPathDir("sDirectoryName:CameraPath", "TestCameraPath");
}   // namespace f4m_142aa21d0

// @f4 0x142aa2220
// `dynamic initializer for 'sCameraPathNif''   main.cpp:1559
namespace f4m_142aa2230 {
// src: PC_PDB_2019 0x142aa2230: sCameraPathNif. One definition, two functions: its dynamic initializer 0x142aa2230 and its atexit
// destructor 0x142bdb5e0.
SettingT<INISettingCollection> sCameraPathNif("sNif:CameraPath", "Cameras\\CameraTest.nif");
}   // namespace f4m_142aa2230

// @f4 0x142aa22e0
// `dynamic initializer for 'sCopyProtectionMessage2''   main.cpp:1594
namespace f4m_142aa22f0 {
// src: PC_PDB_2019 0x142aa22f0: sCopyProtectionMessage2. One definition, two functions: its dynamic initializer 0x142aa22f0 and its atexit
// destructor 0x142bdb660.
SettingT<INISettingCollection> sCopyProtectionMessage2("sCopyProtectionMessage2:CopyProtectionStrings", "Insert the Fallout4 Disc.");
}   // namespace f4m_142aa22f0

// @f4 0x142aa2340
// `dynamic initializer for 'sCopyProtectionMessage''   main.cpp:1592
namespace f4m_142aa2350 {
// src: PC_PDB_2019 0x142aa2350: sCopyProtectionMessage. One definition, two functions: its dynamic initializer 0x142aa2350 and its atexit
// destructor 0x142bdb6a0.
SettingT<INISettingCollection> sCopyProtectionMessage("sCopyProtectionMessage:CopyProtectionStrings", "Unable to find a CD-ROM/DVD drive on this computer.");
}   // namespace f4m_142aa2350

// @f4 0x142aa23a0
// `dynamic initializer for 'sCopyProtectionTitle2''   main.cpp:1593
namespace f4m_142aa23b0 {
// src: PC_PDB_2019 0x142aa23b0: sCopyProtectionTitle2. One definition, two functions: its dynamic initializer 0x142aa23b0 and its atexit
// destructor 0x142bdb6e0.
SettingT<INISettingCollection> sCopyProtectionTitle2("sCopyProtectionTitle2:CopyProtectionStrings", "Fallout4 Disc Not Found");
}   // namespace f4m_142aa23b0

// @f4 0x142aa2400
// `dynamic initializer for 'sCopyProtectionTitle''   main.cpp:1591
namespace f4m_142aa2410 {
// src: PC_PDB_2019 0x142aa2410: sCopyProtectionTitle. One definition, two functions: its dynamic initializer 0x142aa2410 and its atexit
// destructor 0x142bdb720.
SettingT<INISettingCollection> sCopyProtectionTitle("sCopyProtectionTitle:CopyProtectionStrings", "CD-ROM Drive Not Found");
}   // namespace f4m_142aa2410

// @f4 0x142aa2460
// `dynamic initializer for 'sDebugText''   main.cpp:1644
namespace f4m_142aa2470 {
// src: PC_PDB_2019 0x142aa2470: sDebugText. One definition, two functions: its dynamic initializer 0x142aa2470 and its atexit
// destructor 0x142bdb760.
SettingT<INISettingCollection> sDebugText("sDebugText:Display", "VATS");
}   // namespace f4m_142aa2470

// @f4 0x142aa24f0
// `dynamic initializer for 'sEssentialFileCacheList''   main.cpp:1439
namespace f4m_142aa2500 {
// src: PC_PDB_2019 0x142aa2500: sEssentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa2500 and its atexit
// destructor 0x142bdb7b0.
SettingT<INISettingCollection> sEssentialFileCacheList("sEssentialFileCacheList:General", "");
}   // namespace f4m_142aa2500

// @f4 0x142aa2550
// `dynamic initializer for 'sFaceEmotionalIdlesAsset''   main.cpp:1490
namespace f4m_142aa2560 {
// src: PC_PDB_2019 0x142aa2560: sFaceEmotionalIdlesAsset. One definition, two functions: its dynamic initializer 0x142aa2560 and its atexit
// destructor 0x142bdb7f0.
SettingT<INISettingCollection> sFaceEmotionalIdlesAsset("sFaceEmotionalIdlesAsset:FaceGen", "Misc\\FaceEmotions.bin");
}   // namespace f4m_142aa2560

// @f4 0x142aa2610
// `dynamic initializer for 'sHideTexturePath''   main.cpp:1646
namespace f4m_142aa2620 {
// src: PC_PDB_2019 0x142aa2620: sHideTexturePath. One definition, two functions: its dynamic initializer 0x142aa2620 and its atexit
// destructor 0x142bdb870.
SettingT<INISettingCollection> sHideTexturePath("sHideTexturePath:Display", "");
}   // namespace f4m_142aa2620

// @f4 0x142aa2670
// `dynamic initializer for 'sMasterArchiveList''   main.cpp:1442
namespace f4m_142aa2680 {
// src: PC_PDB_2019 0x142aa2680: sMasterArchiveList. One definition, two functions: its dynamic initializer 0x142aa2680 and its atexit
// destructor 0x142bdb8b0.
SettingT<INISettingCollection> sMasterArchiveList("sArchiveList:Archive", "");
}   // namespace f4m_142aa2680

// @f4 0x142aa26d0
// `dynamic initializer for 'sMissingAssetSoundFile''   main.cpp:1539
namespace f4m_142aa26e0 {
// src: PC_PDB_2019 0x142aa26e0: sMissingAssetSoundFile. One definition, two functions: its dynamic initializer 0x142aa26e0 and its atexit
// destructor 0x142bdb8f0.
SettingT<INISettingCollection> sMissingAssetSoundFile("sMissingAssetSoundFile:Audio", "");
}   // namespace f4m_142aa26e0

// @f4 0x142aa2a60
// `dynamic initializer for 'sStartingCell''   main.cpp:1492
namespace f4m_142aa2a70 {
// src: PC_PDB_2019 0x142aa2a70: sStartingCell. One definition, two functions: its dynamic initializer 0x142aa2a70 and its atexit
// destructor 0x142bdbb40.
SettingT<INISettingCollection> sStartingCell("sStartingCell:General", "");
}   // namespace f4m_142aa2a70

// @f4 0x142aa2ac0
// `dynamic initializer for 'sStartingCellX''   main.cpp:1495
namespace f4m_142aa2ad0 {
// src: PC_PDB_2019 0x142aa2ad0: sStartingCellX. One definition, two functions: its dynamic initializer 0x142aa2ad0 and its atexit
// destructor 0x142bdbb80.
SettingT<INISettingCollection> sStartingCellX("sStartingCellX:General", "");
}   // namespace f4m_142aa2ad0

// @f4 0x142aa2b20
// `dynamic initializer for 'sStartingCellY''   main.cpp:1496
namespace f4m_142aa2b30 {
// src: PC_PDB_2019 0x142aa2b30: sStartingCellY. One definition, two functions: its dynamic initializer 0x142aa2b30 and its atexit
// destructor 0x142bdbbc0.
SettingT<INISettingCollection> sStartingCellY("sStartingCellY:General", "");
}   // namespace f4m_142aa2b30

// @f4 0x142aa2b80
// `dynamic initializer for 'sStartingConsoleCommand''   main.cpp:1497
namespace f4m_142aa2b90 {
// src: PC_PDB_2019 0x142aa2b90: sStartingConsoleCommand. One definition, two functions: its dynamic initializer 0x142aa2b90 and its atexit
// destructor 0x142bdbc00.
SettingT<INISettingCollection> sStartingConsoleCommand("sStartingConsoleCommand:General", "");
}   // namespace f4m_142aa2b90

// @f4 0x142aa2be0
// `dynamic initializer for 'sStartingWorld''   main.cpp:1494
namespace f4m_142aa2bf0 {
// src: PC_PDB_2019 0x142aa2bf0: sStartingWorld. One definition, two functions: its dynamic initializer 0x142aa2bf0 and its atexit
// destructor 0x142bdbc40.
SettingT<INISettingCollection> sStartingWorld("sStartingWorld:General", "");
}   // namespace f4m_142aa2bf0

// @f4 0x142aa2c70
// `dynamic initializer for 'sTestFile10''   main.cpp:1483
namespace f4m_142aa2c80 {
// src: PC_PDB_2019 0x142aa2c80: sTestFile10. One definition, two functions: its dynamic initializer 0x142aa2c80 and its atexit
// destructor 0x142bdbc90.
SettingT<INISettingCollection> sTestFile10("sTestFile10:General", "");
}   // namespace f4m_142aa2c80

// @f4 0x142aa2cd0
// `dynamic initializer for 'sTestFile1''   main.cpp:1474
namespace f4m_142aa2ce0 {
// src: PC_PDB_2019 0x142aa2ce0: sTestFile1. One definition, two functions: its dynamic initializer 0x142aa2ce0 and its atexit
// destructor 0x142bdbcd0.
SettingT<INISettingCollection> sTestFile1("sTestFile1:General", "");
}   // namespace f4m_142aa2ce0

// @f4 0x142aa2d30
// `dynamic initializer for 'sTestFile2''   main.cpp:1475
namespace f4m_142aa2d40 {
// src: PC_PDB_2019 0x142aa2d40: sTestFile2. One definition, two functions: its dynamic initializer 0x142aa2d40 and its atexit
// destructor 0x142bdbd10.
SettingT<INISettingCollection> sTestFile2("sTestFile2:General", "");
}   // namespace f4m_142aa2d40

// @f4 0x142aa2d90
// `dynamic initializer for 'sTestFile3''   main.cpp:1476
namespace f4m_142aa2da0 {
// src: PC_PDB_2019 0x142aa2da0: sTestFile3. One definition, two functions: its dynamic initializer 0x142aa2da0 and its atexit
// destructor 0x142bdbd50.
SettingT<INISettingCollection> sTestFile3("sTestFile3:General", "");
}   // namespace f4m_142aa2da0

// @f4 0x142aa2df0
// `dynamic initializer for 'sTestFile4''   main.cpp:1477
namespace f4m_142aa2e00 {
// src: PC_PDB_2019 0x142aa2e00: sTestFile4. One definition, two functions: its dynamic initializer 0x142aa2e00 and its atexit
// destructor 0x142bdbd90.
SettingT<INISettingCollection> sTestFile4("sTestFile4:General", "");
}   // namespace f4m_142aa2e00

// @f4 0x142aa2e50
// `dynamic initializer for 'sTestFile5''   main.cpp:1478
namespace f4m_142aa2e60 {
// src: PC_PDB_2019 0x142aa2e60: sTestFile5. One definition, two functions: its dynamic initializer 0x142aa2e60 and its atexit
// destructor 0x142bdbdd0.
SettingT<INISettingCollection> sTestFile5("sTestFile5:General", "");
}   // namespace f4m_142aa2e60

// @f4 0x142aa2eb0
// `dynamic initializer for 'sTestFile6''   main.cpp:1479
namespace f4m_142aa2ec0 {
// src: PC_PDB_2019 0x142aa2ec0: sTestFile6. One definition, two functions: its dynamic initializer 0x142aa2ec0 and its atexit
// destructor 0x142bdbe10.
SettingT<INISettingCollection> sTestFile6("sTestFile6:General", "");
}   // namespace f4m_142aa2ec0

// @f4 0x142aa2f10
// `dynamic initializer for 'sTestFile7''   main.cpp:1480
namespace f4m_142aa2f20 {
// src: PC_PDB_2019 0x142aa2f20: sTestFile7. One definition, two functions: its dynamic initializer 0x142aa2f20 and its atexit
// destructor 0x142bdbe50.
SettingT<INISettingCollection> sTestFile7("sTestFile7:General", "");
}   // namespace f4m_142aa2f20

// @f4 0x142aa2f70
// `dynamic initializer for 'sTestFile8''   main.cpp:1481
namespace f4m_142aa2f80 {
// src: PC_PDB_2019 0x142aa2f80: sTestFile8. One definition, two functions: its dynamic initializer 0x142aa2f80 and its atexit
// destructor 0x142bdbe90.
SettingT<INISettingCollection> sTestFile8("sTestFile8:General", "");
}   // namespace f4m_142aa2f80

// @f4 0x142aa2fd0
// `dynamic initializer for 'sTestFile9''   main.cpp:1482
namespace f4m_142aa2fe0 {
// src: PC_PDB_2019 0x142aa2fe0: sTestFile9. One definition, two functions: its dynamic initializer 0x142aa2fe0 and its atexit
// destructor 0x142bdbed0.
SettingT<INISettingCollection> sTestFile9("sTestFile9:General", "");
}   // namespace f4m_142aa2fe0

// @f4 0x142aa3030
// `dynamic initializer for 'sUnessentialFileCacheList''   main.cpp:1440
namespace f4m_142aa3040 {
// src: PC_PDB_2019 0x142aa3040: sUnessentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa3040 and its atexit
// destructor 0x142bdbf10.
SettingT<INISettingCollection> sUnessentialFileCacheList("sUnessentialFileCacheList:General", "");
}   // namespace f4m_142aa3040

// @f4 0x142aa30e0
// `dynamic initializer for 'uESMPageCacheMaxPageCount''   main.cpp:1508
namespace f4m_142aa30f0 {
// src: PC_PDB_2019 0x142aa30f0: uESMPageCacheMaxPageCount. One definition, two functions: its dynamic initializer 0x142aa30f0 and its atexit
// destructor 0x142bdc000.
SettingT<INISettingCollection> uESMPageCacheMaxPageCount("uESMPageCacheMaxPageCount:General", 5000u);
}   // namespace f4m_142aa30f0

// @f4 0x142aa3140
// `dynamic initializer for 'uMaxSizeForCachedSound''   main.cpp:1526
namespace f4m_142aa3150 {
// src: PC_PDB_2019 0x142aa3150: uMaxSizeForCachedSound. One definition, two functions: its dynamic initializer 0x142aa3150 and its atexit
// destructor 0x142bdc040.
SettingT<INISettingCollection> uMaxSizeForCachedSound("uMaxSizeForCachedSound:Audio", 262144u);
}   // namespace f4m_142aa3150

// @f4 0x142aa31a0
// `dynamic initializer for 'uStreamingThreshold''   main.cpp:1541
namespace f4m_142aa31b0 {
// src: PC_PDB_2019 0x142aa31b0: uStreamingThreshold. One definition, two functions: its dynamic initializer 0x142aa31b0 and its atexit
// destructor 0x142bdc080.
SettingT<INISettingCollection> uStreamingThreshold("uStreamingThreshold:Audio", 4194304u);
}   // namespace f4m_142aa31b0

// @f4 0x142aa3200
// `dynamic initializer for 'uiAudioHWThread''   main.cpp:1536
namespace f4m_142aa3210 {
// src: PC_PDB_2019 0x142aa3210: uiAudioHWThread. One definition, two functions: its dynamic initializer 0x142aa3210 and its atexit
// destructor 0x142bdc0c0.
SettingT<INISettingCollection> uiAudioHWThread("uiAudioHWThread:Audio", 2u);
}   // namespace f4m_142aa3210

// @f4 0x142aa3260
// `dynamic initializer for 'uiInitialCacheSize''   main.cpp:1537
namespace f4m_142aa3270 {
// src: PC_PDB_2019 0x142aa3270: uiInitialCacheSize. One definition, two functions: its dynamic initializer 0x142aa3270 and its atexit
// destructor 0x142bdc100.
SettingT<INISettingCollection> uiInitialCacheSize("uiInitialCacheSize:Audio", 1048576u);
}   // namespace f4m_142aa3270

// @f4 0x142aa32c0
// `dynamic initializer for 'uiMaxAudioCacheSize''   main.cpp:1538
namespace f4m_142aa32d0 {
// src: PC_PDB_2019 0x142aa32d0: uiMaxAudioCacheSize. One definition, two functions: its dynamic initializer 0x142aa32d0 and its atexit
// destructor 0x142bdc140.
SettingT<INISettingCollection> uiMaxAudioCacheSize("uiMaxAudioCacheSize:Audio", 2097152u);
}   // namespace f4m_142aa32d0

// @f4 0x142bd9a50
// `dynamic atexit destructor for 'bAllowMergeInstancing''
namespace f4m_142bd9a60 {
// src: PC_PDB_2019 0x142a9f730: bAllowMergeInstancing. One definition, two functions: its dynamic initializer 0x142a9f730 and its atexit
// destructor 0x142bd9a60.
SettingT<INISettingCollection> bAllowMergeInstancing("bAllowMergeInstancing:Display", true);
}   // namespace f4m_142bd9a60

// @f4 0x142bd9a90
// `dynamic atexit destructor for 'bAllowTextureFallback''
namespace f4m_142bd9aa0 {
// src: PC_PDB_2019 0x142a9f790: bAllowTextureFallback. One definition, two functions: its dynamic initializer 0x142a9f790 and its atexit
// destructor 0x142bd9aa0.
SettingT<INISettingCollection> bAllowTextureFallback("bAllowTextureFallback:General", true);
}   // namespace f4m_142bd9aa0

// @f4 0x142bd9ad0
// `dynamic atexit destructor for 'bAllowYesToAll''
namespace f4m_142bd9ae0 {
// src: PC_PDB_2019 0x142a9f7f0: bAllowYesToAll. One definition, two functions: its dynamic initializer 0x142a9f7f0 and its atexit
// destructor 0x142bd9ae0.
SettingT<INISettingCollection> bAllowYesToAll("bAllowYesToAll:MESSAGES", true);
}   // namespace f4m_142bd9ae0

// @f4 0x142bd9b10
// `dynamic atexit destructor for 'bAlwaysActive''
namespace f4m_142bd9b20 {
// src: PC_PDB_2019 0x142a9f850: bAlwaysActive. One definition, two functions: its dynamic initializer 0x142a9f850 and its atexit
// destructor 0x142bd9b20.
SettingT<INISettingCollection> bAlwaysActive("bAlwaysActive:General", false);
}   // namespace f4m_142bd9b20

// @f4 0x142bd9b50
// `dynamic atexit destructor for 'bAutoloadDLC''
namespace f4m_142bd9b60 {
// src: PC_PDB_2019 0x142a9f8b0: bAutoloadDLC. One definition, two functions: its dynamic initializer 0x142a9f8b0 and its atexit
// destructor 0x142bd9b60.
SettingT<INISettingCollection> bAutoloadDLC("bAutoloadDLC:General", true);
}   // namespace f4m_142bd9b60

// @f4 0x142bd9b90
// `dynamic atexit destructor for 'bBlockMessageBoxes''
namespace f4m_142bd9ba0 {
// src: PC_PDB_2019 0x142a9f910: bBlockMessageBoxes. One definition, two functions: its dynamic initializer 0x142a9f910 and its atexit
// destructor 0x142bd9ba0.
SettingT<INISettingCollection> bBlockMessageBoxes("bBlockMessageBoxes:MESSAGES", true);
}   // namespace f4m_142bd9ba0

// @f4 0x142bd9bd0
// `dynamic atexit destructor for 'bBuildPrimitives''
namespace f4m_142bd9be0 {
// src: PC_PDB_2019 0x142a9f970: bBuildPrimitives. One definition, two functions: its dynamic initializer 0x142a9f970 and its atexit
// destructor 0x142bd9be0.
SettingT<INISettingCollection> bBuildPrimitives("bBuildPrimitives:Display", false);
}   // namespace f4m_142bd9be0

// @f4 0x142bd9c10
// `dynamic atexit destructor for 'bCRTMemoryChecks''
namespace f4m_142bd9c20 {
// src: PC_PDB_2019 0x142a9f9d0: bCRTMemoryChecks. One definition, two functions: its dynamic initializer 0x142a9f9d0 and its atexit
// destructor 0x142bd9c20.
SettingT<INISettingCollection> bCRTMemoryChecks("bCRTMemoryChecks:General", false);
}   // namespace f4m_142bd9c20

// @f4 0x142bd9c50
// `dynamic atexit destructor for 'bCameraPathRecord''
namespace f4m_142bd9c60 {
// src: PC_PDB_2019 0x142a9fa30: bCameraPathRecord. One definition, two functions: its dynamic initializer 0x142a9fa30 and its atexit
// destructor 0x142bd9c60.
SettingT<INISettingCollection> bCameraPathRecord("bRecord:CameraPath", false);
}   // namespace f4m_142bd9c60

// @f4 0x142bd9c90
// `dynamic atexit destructor for 'bCameraPathStart''
namespace f4m_142bd9ca0 {
// src: PC_PDB_2019 0x142a9fa90: bCameraPathStart. One definition, two functions: its dynamic initializer 0x142a9fa90 and its atexit
// destructor 0x142bd9ca0.
SettingT<INISettingCollection> bCameraPathStart("bStart:CameraPath", false);
}   // namespace f4m_142bd9ca0

// @f4 0x142bd9cd0
// `dynamic atexit destructor for 'bChangeTimeMultSlowly''
namespace f4m_142bd9ce0 {
// src: PC_PDB_2019 0x142a9faf0: bChangeTimeMultSlowly. One definition, two functions: its dynamic initializer 0x142a9faf0 and its atexit
// destructor 0x142bd9ce0.
SettingT<INISettingCollection> bChangeTimeMultSlowly("bChangeTimeMultSlowly:General", true);
}   // namespace f4m_142bd9ce0

// @f4 0x142bd9d10
// `dynamic atexit destructor for 'bCheckRuntimeCollisions''
namespace f4m_142bd9d20 {
// src: PC_PDB_2019 0x142a9fb50: bCheckRuntimeCollisions. One definition, two functions: its dynamic initializer 0x142a9fb50 and its atexit
// destructor 0x142bd9d20.
SettingT<INISettingCollection> bCheckRuntimeCollisions("bCheckRuntimeCollisions:Archive", false);
}   // namespace f4m_142bd9d20

// @f4 0x142bd9d50
// `dynamic atexit destructor for 'bDisableAssertQueuing''
namespace f4m_142bd9d60 {
// src: PC_PDB_2019 0x142a9fbb0: bDisableAssertQueuing. One definition, two functions: its dynamic initializer 0x142a9fbb0 and its atexit
// destructor 0x142bd9d60.
SettingT<INISettingCollection> bDisableAssertQueuing("bDisableAssertQueuing:MESSAGES", true);
}   // namespace f4m_142bd9d60

// @f4 0x142bd9d90
// `dynamic atexit destructor for 'bDisplayBoundingVolumes''
namespace f4m_142bd9da0 {
// src: PC_PDB_2019 0x142a9fc10: bDisplayBoundingVolumes. One definition, two functions: its dynamic initializer 0x142a9fc10 and its atexit
// destructor 0x142bd9da0.
SettingT<INISettingCollection> bDisplayBoundingVolumes("bDisplayBoundingVolumes:General", false);
}   // namespace f4m_142bd9da0

// @f4 0x142bd9dd0
// `dynamic atexit destructor for 'bDisplayLODLandINI''
namespace f4m_142bd9de0 {
// src: PC_PDB_2019 0x142a9fc70: bDisplayLODLandINI. One definition, two functions: its dynamic initializer 0x142a9fc70 and its atexit
// destructor 0x142bd9de0.
SettingT<INISettingCollection> bDisplayLODLandINI("bDisplayLODLand:LOD", true);
}   // namespace f4m_142bd9de0

// @f4 0x142bd9e10
// `dynamic atexit destructor for 'bDynamicObjectQueryManager''
namespace f4m_142bd9e20 {
// src: PC_PDB_2019 0x142a9fcd0: bDynamicObjectQueryManager. One definition, two functions: its dynamic initializer 0x142a9fcd0 and its atexit
// destructor 0x142bd9e20.
SettingT<INISettingCollection> bDynamicObjectQueryManager("bDynamicObjectQueryManager:Display", true);
}   // namespace f4m_142bd9e20

// @f4 0x142bd9e50
// `dynamic atexit destructor for 'bEnableAsyncLoads''
namespace f4m_142bd9e60 {
// src: PC_PDB_2019 0x142a9fd30: bEnableAsyncLoads. One definition, two functions: its dynamic initializer 0x142a9fd30 and its atexit
// destructor 0x142bd9e60.
SettingT<INISettingCollection> bEnableAsyncLoads("bEnableAsyncLoads:Audio", true);
}   // namespace f4m_142bd9e60

// @f4 0x142bd9e90
// `dynamic atexit destructor for 'bEnableAudio''
namespace f4m_142bd9ea0 {
// src: PC_PDB_2019 0x142a9fd90: bEnableAudio. One definition, two functions: its dynamic initializer 0x142a9fd90 and its atexit
// destructor 0x142bd9ea0.
SettingT<INISettingCollection> bEnableAudio("bEnableAudio:Audio", true);
}   // namespace f4m_142bd9ea0

// @f4 0x142bd9ed0
// `dynamic atexit destructor for 'bEnableBoundingVolumeOcclusion''
namespace f4m_142bd9ee0 {
// src: PC_PDB_2019 0x142a9fdf0: bEnableBoundingVolumeOcclusion. One definition, two functions: its dynamic initializer 0x142a9fdf0 and its atexit
// destructor 0x142bd9ee0.
SettingT<INISettingCollection> bEnableBoundingVolumeOcclusion("bEnableBoundingVolumeOcclusion:General", true);
}   // namespace f4m_142bd9ee0

// @f4 0x142bd9f10
// `dynamic atexit destructor for 'bEnableFileCaching''
namespace f4m_142bd9f20 {
// src: PC_PDB_2019 0x142a9fe50: bEnableFileCaching. One definition, two functions: its dynamic initializer 0x142a9fe50 and its atexit
// destructor 0x142bd9f20.
SettingT<INISettingCollection> bEnableFileCaching("bEnableFileCaching:General", false);
}   // namespace f4m_142bd9f20

// @f4 0x142bd9f50
// `dynamic atexit destructor for 'bEnableFileStreamer''
namespace f4m_142bd9f60 {
// src: PC_PDB_2019 0x142a9feb0: bEnableFileStreamer. One definition, two functions: its dynamic initializer 0x142a9feb0 and its atexit
// destructor 0x142bd9f60.
SettingT<INISettingCollection> bEnableFileStreamer("bEnableFileStreamer:General", true);
}   // namespace f4m_142bd9f60

// @f4 0x142bd9f90
// `dynamic atexit destructor for 'bEnableLayerDebugging''
namespace f4m_142bd9fa0 {
// src: PC_PDB_2019 0x142a9ff10: bEnableLayerDebugging. One definition, two functions: its dynamic initializer 0x142a9ff10 and its atexit
// destructor 0x142bd9fa0.
SettingT<INISettingCollection> bEnableLayerDebugging("bEnableLayerDebugging:Controls", true);
}   // namespace f4m_142bd9fa0

// @f4 0x142bd9fd0
// `dynamic atexit destructor for 'bInvalidateOlderFiles''
namespace f4m_142bd9fe0 {
// src: PC_PDB_2019 0x142a9ff70: bInvalidateOlderFiles. One definition, two functions: its dynamic initializer 0x142a9ff70 and its atexit
// destructor 0x142bd9fe0.
SettingT<INISettingCollection> bInvalidateOlderFiles("bInvalidateOlderFiles:Archive", false);
}   // namespace f4m_142bd9fe0

// @f4 0x142bda010
// `dynamic atexit destructor for 'bLaunchVisibilityQueriesInPlayerUpdate''
namespace f4m_142bda020 {
// src: PC_PDB_2019 0x142a9ffd0: bLaunchVisibilityQueriesInPlayerUpdate. One definition, two functions: its dynamic initializer 0x142a9ffd0 and its atexit
// destructor 0x142bda020.
SettingT<INISettingCollection> bLaunchVisibilityQueriesInPlayerUpdate("bLaunchVisibilityQueriesInPlayerUpdate:General", true);
}   // namespace f4m_142bda020

// @f4 0x142bda050
// `dynamic atexit destructor for 'bLoadMarkers''
namespace f4m_142bda060 {
// src: PC_PDB_2019 0x142aa0030: bLoadMarkers. One definition, two functions: its dynamic initializer 0x142aa0030 and its atexit
// destructor 0x142bda060.
SettingT<INISettingCollection> bLoadMarkers("bLoadMarkers:Display", true);
}   // namespace f4m_142bda060

// @f4 0x142bda090
// `dynamic atexit destructor for 'bMergeInstancingOnAllCombinedMeshes''
namespace f4m_142bda0a0 {
// src: PC_PDB_2019 0x142aa0090: bMergeInstancingOnAllCombinedMeshes. One definition, two functions: its dynamic initializer 0x142aa0090 and its atexit
// destructor 0x142bda0a0.
SettingT<INISettingCollection> bMergeInstancingOnAllCombinedMeshes("bMergeInstancingOnAllCombinedMeshes:Display", false);
}   // namespace f4m_142bda0a0

// @f4 0x142bda0d0
// `dynamic atexit destructor for 'bMultiThreadedAccumulation''
namespace f4m_142bda0e0 {
// src: PC_PDB_2019 0x142aa00f0: bMultiThreadedAccumulation. One definition, two functions: its dynamic initializer 0x142aa00f0 and its atexit
// destructor 0x142bda0e0.
SettingT<INISettingCollection> bMultiThreadedAccumulation("bMultiThreadedAccumulation:Display", true);
}   // namespace f4m_142bda0e0

// @f4 0x142bda110
// `dynamic atexit destructor for 'bMultiThreadedRendering''
namespace f4m_142bda120 {
// src: PC_PDB_2019 0x142aa0150: bMultiThreadedRendering. One definition, two functions: its dynamic initializer 0x142aa0150 and its atexit
// destructor 0x142bda120.
SettingT<INISettingCollection> bMultiThreadedRendering("bMultiThreadedRendering:Display", false);
}   // namespace f4m_142bda120

// @f4 0x142bda150
// `dynamic atexit destructor for 'bMultiThreadedRenderingDFL''
namespace f4m_142bda160 {
// src: PC_PDB_2019 0x142aa01b0: bMultiThreadedRenderingDFL. One definition, two functions: its dynamic initializer 0x142aa01b0 and its atexit
// destructor 0x142bda160.
SettingT<INISettingCollection> bMultiThreadedRenderingDFL("bMultiThreadedRenderingDFL:Display", false);
}   // namespace f4m_142bda160

// @f4 0x142bda190
// `dynamic atexit destructor for 'bMultiThreadedRenderingFWD''
namespace f4m_142bda1a0 {
// src: PC_PDB_2019 0x142aa0210: bMultiThreadedRenderingFWD. One definition, two functions: its dynamic initializer 0x142aa0210 and its atexit
// destructor 0x142bda1a0.
SettingT<INISettingCollection> bMultiThreadedRenderingFWD("bMultiThreadedRenderingFWD:Display", false);
}   // namespace f4m_142bda1a0

// @f4 0x142bda1d0
// `dynamic atexit destructor for 'bMultiThreadedRenderingPPLD''
namespace f4m_142bda1e0 {
// src: PC_PDB_2019 0x142aa0270: bMultiThreadedRenderingPPLD. One definition, two functions: its dynamic initializer 0x142aa0270 and its atexit
// destructor 0x142bda1e0.
SettingT<INISettingCollection> bMultiThreadedRenderingPPLD("bMultiThreadedRenderingPPLD:Display", false);
}   // namespace f4m_142bda1e0

// @f4 0x142bda210
// `dynamic atexit destructor for 'bMultiThreadedRenderingPPM''
namespace f4m_142bda220 {
// src: PC_PDB_2019 0x142aa02d0: bMultiThreadedRenderingPPM. One definition, two functions: its dynamic initializer 0x142aa02d0 and its atexit
// destructor 0x142bda220.
SettingT<INISettingCollection> bMultiThreadedRenderingPPM("bMultiThreadedRenderingPPM:Display", false);
}   // namespace f4m_142bda220

// @f4 0x142bda250
// `dynamic atexit destructor for 'bMultiThreadedRenderingUNP''
namespace f4m_142bda260 {
// src: PC_PDB_2019 0x142aa0330: bMultiThreadedRenderingUNP. One definition, two functions: its dynamic initializer 0x142aa0330 and its atexit
// destructor 0x142bda260.
SettingT<INISettingCollection> bMultiThreadedRenderingUNP("bMultiThreadedRenderingUNP:Display", true);
}   // namespace f4m_142bda260

// @f4 0x142bda290
// `dynamic atexit destructor for 'bPauseMenuDrawOptimization''
namespace f4m_142bda2a0 {
// src: PC_PDB_2019 0x142aa0390: bPauseMenuDrawOptimization. One definition, two functions: its dynamic initializer 0x142aa0390 and its atexit
// destructor 0x142bda2a0.
SettingT<INISettingCollection> bPauseMenuDrawOptimization("bPauseMenuDrawOptimization:Display", true);
}   // namespace f4m_142bda2a0

// @f4 0x142bda310
// `dynamic atexit destructor for 'bPipboyCompanionEnabled''
namespace f4m_142bda320 {
// src: PC_PDB_2019 0x142aa0450: bPipboyCompanionEnabled. One definition, two functions: its dynamic initializer 0x142aa0450 and its atexit
// destructor 0x142bda320.
SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled("bPipboyCompanionEnabled:General", false);
}   // namespace f4m_142bda320

// @f4 0x142bda350
// `dynamic atexit destructor for 'bPreCullActors''
namespace f4m_142bda360 {
// src: PC_PDB_2019 0x142aa04b0: bPreCullActors. One definition, two functions: its dynamic initializer 0x142aa04b0 and its atexit
// destructor 0x142bda360.
SettingT<INISettingCollection> bPreCullActors("bPreCullActors:General", true);
}   // namespace f4m_142bda360

// @f4 0x142bda390
// `dynamic atexit destructor for 'bPreloadPlayerFlyMountPathCells''
namespace f4m_142bda3a0 {
// src: PC_PDB_2019 0x142aa0510: bPreloadPlayerFlyMountPathCells. One definition, two functions: its dynamic initializer 0x142aa0510 and its atexit
// destructor 0x142bda3a0.
SettingT<INISettingCollection> bPreloadPlayerFlyMountPathCells("bPreloadPlayerFlyMountPathCells:General", true);
}   // namespace f4m_142bda3a0

// @f4 0x142bda3d0
// `dynamic atexit destructor for 'bRunVTuneTest''
namespace f4m_142bda3e0 {
// src: PC_PDB_2019 0x142aa0570: bRunVTuneTest. One definition, two functions: its dynamic initializer 0x142aa0570 and its atexit
// destructor 0x142bda3e0.
SettingT<INISettingCollection> bRunVTuneTest("bRunVTuneTest:General", false);
}   // namespace f4m_142bda3e0

// @f4 0x142bda410
// `dynamic atexit destructor for 'bShowMarkersGame''
namespace f4m_142bda420 {
// src: PC_PDB_2019 0x142aa05d0: bShowMarkersGame. One definition, two functions: its dynamic initializer 0x142aa05d0 and its atexit
// destructor 0x142bda420.
SettingT<INISettingCollection> bShowMarkersGame("bShowMarkers:Display", false);
}   // namespace f4m_142bda420

// @f4 0x142bda450
// `dynamic atexit destructor for 'bSkipStreamInstall''
namespace f4m_142bda460 {
// src: PC_PDB_2019 0x142aa0630: bSkipStreamInstall. One definition, two functions: its dynamic initializer 0x142aa0630 and its atexit
// destructor 0x142bda460.
SettingT<INISettingCollection> bSkipStreamInstall("bSkipStreamInstall:StreamInstall", true);
}   // namespace f4m_142bda460

// @f4 0x142bda490
// `dynamic atexit destructor for 'bUseArchives''
namespace f4m_142bda4a0 {
// src: PC_PDB_2019 0x142aa0690: bUseArchives. One definition, two functions: its dynamic initializer 0x142aa0690 and its atexit
// destructor 0x142bda4a0.
SettingT<INISettingCollection> bUseArchives("bUseArchives:Archive", true);
}   // namespace f4m_142bda4a0

// @f4 0x142bda4d0
// `dynamic atexit destructor for 'bUseBackgroundFileLoader''
namespace f4m_142bda4e0 {
// src: PC_PDB_2019 0x142aa06f0: bUseBackgroundFileLoader. One definition, two functions: its dynamic initializer 0x142aa06f0 and its atexit
// destructor 0x142bda4e0.
SettingT<INISettingCollection> bUseBackgroundFileLoader("bUseBackgroundFileLoader:BackgroundLoad", false);
}   // namespace f4m_142bda4e0

// @f4 0x142bda510
// `dynamic atexit destructor for 'bUseHardDriveCache''
namespace f4m_142bda520 {
// src: PC_PDB_2019 0x142aa0750: bUseHardDriveCache. One definition, two functions: its dynamic initializer 0x142aa0750 and its atexit
// destructor 0x142bda520.
SettingT<INISettingCollection> bUseHardDriveCache("bUseHardDriveCache:General", false);
}   // namespace f4m_142bda520

// @f4 0x142bda550
// `dynamic atexit destructor for 'bUsePlayerFlyMountCellNextCellQueue''
namespace f4m_142bda560 {
// src: PC_PDB_2019 0x142aa07b0: bUsePlayerFlyMountCellNextCellQueue. One definition, two functions: its dynamic initializer 0x142aa07b0 and its atexit
// destructor 0x142bda560.
SettingT<INISettingCollection> bUsePlayerFlyMountCellNextCellQueue("bUsePlayerFlyMountCellNextCellQueue:General", true);
}   // namespace f4m_142bda560

// @f4 0x142bda590
// `dynamic atexit destructor for 'bUsePlayerFlyMountCellUpdateCustomGridCenter''
namespace f4m_142bda5a0 {
// src: PC_PDB_2019 0x142aa0810: bUsePlayerFlyMountCellUpdateCustomGridCenter. One definition, two functions: its dynamic initializer 0x142aa0810 and its atexit
// destructor 0x142bda5a0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateCustomGridCenter("bUsePlayerFlyMountCellUpdateCustomGridCenter:General", true);
}   // namespace f4m_142bda5a0

// @f4 0x142bda5d0
// `dynamic atexit destructor for 'bUsePlayerFlyMountCellUpdateLogic''
namespace f4m_142bda5e0 {
// src: PC_PDB_2019 0x142aa0870: bUsePlayerFlyMountCellUpdateLogic. One definition, two functions: its dynamic initializer 0x142aa0870 and its atexit
// destructor 0x142bda5e0.
SettingT<INISettingCollection> bUsePlayerFlyMountCellUpdateLogic("bUsePlayerFlyMountCellUpdateLogic:General", true);
}   // namespace f4m_142bda5e0

// @f4 0x142bda610
// `dynamic atexit destructor for 'bUsePlayerFlyMountSpeedScale''
namespace f4m_142bda620 {
// src: PC_PDB_2019 0x142aa08d0: bUsePlayerFlyMountSpeedScale. One definition, two functions: its dynamic initializer 0x142aa08d0 and its atexit
// destructor 0x142bda620.
SettingT<INISettingCollection> bUsePlayerFlyMountSpeedScale("bUsePlayerFlyMountSpeedScale:General", true);
}   // namespace f4m_142bda620

// @f4 0x142bda650
// `dynamic atexit destructor for 'bUseSunbeams''
namespace f4m_142bda660 {
// src: PC_PDB_2019 0x142aa0930: bUseSunbeams. One definition, two functions: its dynamic initializer 0x142aa0930 and its atexit
// destructor 0x142bda660.
SettingT<INISettingCollection> bUseSunbeams("bUseSunbeams:Display", false);
}   // namespace f4m_142bda660

// @f4 0x142bda690
// `dynamic atexit destructor for 'bUseThreadedMorpher''
namespace f4m_142bda6a0 {
// src: PC_PDB_2019 0x142aa0990: bUseThreadedMorpher. One definition, two functions: its dynamic initializer 0x142aa0990 and its atexit
// destructor 0x142bda6a0.
SettingT<INISettingCollection> bUseThreadedMorpher("bUseThreadedMorpher:General", false);
}   // namespace f4m_142bda6a0

// @f4 0x142bda6d0
// `dynamic atexit destructor for 'bUseThreadedParticleSystem''
namespace f4m_142bda6e0 {
// src: PC_PDB_2019 0x142aa09f0: bUseThreadedParticleSystem. One definition, two functions: its dynamic initializer 0x142aa09f0 and its atexit
// destructor 0x142bda6e0.
SettingT<INISettingCollection> bUseThreadedParticleSystem("bUseThreadedParticleSystem:General", false);
}   // namespace f4m_142bda6e0

// @f4 0x142bda710
// `dynamic atexit destructor for 'bUseThreadedTempEffects''
namespace f4m_142bda720 {
// src: PC_PDB_2019 0x142aa0a50: bUseThreadedTempEffects. One definition, two functions: its dynamic initializer 0x142aa0a50 and its atexit
// destructor 0x142bda720.
SettingT<INISettingCollection> bUseThreadedTempEffects("bUseThreadedTempEffects:General", true);
}   // namespace f4m_142bda720

// @f4 0x142bda750
// `dynamic atexit destructor for 'bUseWindowsMessageBox''
namespace f4m_142bda760 {
// src: PC_PDB_2019 0x142aa0ab0: bUseWindowsMessageBox. One definition, two functions: its dynamic initializer 0x142aa0ab0 and its atexit
// destructor 0x142bda760.
SettingT<INISettingCollection> bUseWindowsMessageBox("bUseWindowsMessageBox:MESSAGES", false);
}   // namespace f4m_142bda760

// @f4 0x142bda820
// `dynamic atexit destructor for 'fDefaultMasterVolume''
namespace f4m_142bda830 {
// src: PC_PDB_2019 0x142aa0c50: fDefaultMasterVolume. One definition, two functions: its dynamic initializer 0x142aa0c50 and its atexit
// destructor 0x142bda830.
SettingT<INISettingCollection> fDefaultMasterVolume("fDefaultMasterVolume:Audio", 1.0f);
}   // namespace f4m_142bda830

// @f4 0x142bda8a0
// `dynamic atexit destructor for 'fLODFadeOutActorMultCity''
namespace f4m_142bda8b0 {
// src: PC_PDB_2019 0x142aa0d30: fLODFadeOutActorMultCity. One definition, two functions: its dynamic initializer 0x142aa0d30 and its atexit
// destructor 0x142bda8b0.
SettingT<INISettingCollection> fLODFadeOutActorMultCity("fLODFadeOutActorMultCity:LOD", 1.0f);
}   // namespace f4m_142bda8b0

// @f4 0x142bda8e0
// `dynamic atexit destructor for 'fLODFadeOutActorMultComplex''
namespace f4m_142bda8f0 {
// src: PC_PDB_2019 0x142aa0da0: fLODFadeOutActorMultComplex. One definition, two functions: its dynamic initializer 0x142aa0da0 and its atexit
// destructor 0x142bda8f0.
SettingT<INISettingCollection> fLODFadeOutActorMultComplex("fLODFadeOutActorMultComplex:LOD", 1.0f);
}   // namespace f4m_142bda8f0

// @f4 0x142bda920
// `dynamic atexit destructor for 'fLODFadeOutActorMultInterior''
namespace f4m_142bda930 {
// src: PC_PDB_2019 0x142aa0e10: fLODFadeOutActorMultInterior. One definition, two functions: its dynamic initializer 0x142aa0e10 and its atexit
// destructor 0x142bda930.
SettingT<INISettingCollection> fLODFadeOutActorMultInterior("fLODFadeOutActorMultInterior:LOD", 1.0f);
}   // namespace f4m_142bda930

// @f4 0x142bda960
// `dynamic atexit destructor for 'fLODFadeOutItemMultCity''
namespace f4m_142bda970 {
// src: PC_PDB_2019 0x142aa0e80: fLODFadeOutItemMultCity. One definition, two functions: its dynamic initializer 0x142aa0e80 and its atexit
// destructor 0x142bda970.
SettingT<INISettingCollection> fLODFadeOutItemMultCity("fLODFadeOutItemMultCity:LOD", 1.0f);
}   // namespace f4m_142bda970

// @f4 0x142bda9a0
// `dynamic atexit destructor for 'fLODFadeOutItemMultComplex''
namespace f4m_142bda9b0 {
// src: PC_PDB_2019 0x142aa0ef0: fLODFadeOutItemMultComplex. One definition, two functions: its dynamic initializer 0x142aa0ef0 and its atexit
// destructor 0x142bda9b0.
SettingT<INISettingCollection> fLODFadeOutItemMultComplex("fLODFadeOutItemMultComplex:LOD", 1.0f);
}   // namespace f4m_142bda9b0

// @f4 0x142bda9e0
// `dynamic atexit destructor for 'fLODFadeOutItemMultInterior''
namespace f4m_142bda9f0 {
// src: PC_PDB_2019 0x142aa0f60: fLODFadeOutItemMultInterior. One definition, two functions: its dynamic initializer 0x142aa0f60 and its atexit
// destructor 0x142bda9f0.
SettingT<INISettingCollection> fLODFadeOutItemMultInterior("fLODFadeOutItemMultInterior:LOD", 1.0f);
}   // namespace f4m_142bda9f0

// @f4 0x142bdaa20
// `dynamic atexit destructor for 'fLODFadeOutObjectMultCity''
namespace f4m_142bdaa30 {
// src: PC_PDB_2019 0x142aa0fd0: fLODFadeOutObjectMultCity. One definition, two functions: its dynamic initializer 0x142aa0fd0 and its atexit
// destructor 0x142bdaa30.
SettingT<INISettingCollection> fLODFadeOutObjectMultCity("fLODFadeOutObjectMultCity:LOD", 1.0f);
}   // namespace f4m_142bdaa30

// @f4 0x142bdaa60
// `dynamic atexit destructor for 'fLODFadeOutObjectMultComplex''
namespace f4m_142bdaa70 {
// src: PC_PDB_2019 0x142aa1040: fLODFadeOutObjectMultComplex. One definition, two functions: its dynamic initializer 0x142aa1040 and its atexit
// destructor 0x142bdaa70.
SettingT<INISettingCollection> fLODFadeOutObjectMultComplex("fLODFadeOutObjectMultComplex:LOD", 1.0f);
}   // namespace f4m_142bdaa70

// @f4 0x142bdaaa0
// `dynamic atexit destructor for 'fLODFadeOutObjectMultInterior''
namespace f4m_142bdaab0 {
// src: PC_PDB_2019 0x142aa10b0: fLODFadeOutObjectMultInterior. One definition, two functions: its dynamic initializer 0x142aa10b0 and its atexit
// destructor 0x142bdaab0.
SettingT<INISettingCollection> fLODFadeOutObjectMultInterior("fLODFadeOutObjectMultInterior:LOD", 1.0f);
}   // namespace f4m_142bdaab0

// @f4 0x142bdaae0
// `dynamic atexit destructor for 'fLODLandDropAmount''
namespace f4m_142bdaaf0 {
// src: PC_PDB_2019 0x142aa1120: fLODLandDropAmount. One definition, two functions: its dynamic initializer 0x142aa1120 and its atexit
// destructor 0x142bdaaf0.
SettingT<INISettingCollection> fLODLandDropAmount("fLODLandDropAmount:LOD", 230.0f);
}   // namespace f4m_142bdaaf0

// @f4 0x142bdab20
// `dynamic atexit destructor for 'fLODLandVerticalBias''
namespace f4m_142bdab30 {
// src: PC_PDB_2019 0x142aa1190: fLODLandVerticalBias. One definition, two functions: its dynamic initializer 0x142aa1190 and its atexit
// destructor 0x142bdab30.
SettingT<INISettingCollection> fLODLandVerticalBias("fLODLandVerticalBias:LOD", 0.0f);
}   // namespace f4m_142bdab30

// @f4 0x142bdab60
// `dynamic atexit destructor for 'fLODTreeMipMapLODBiasINI''
namespace f4m_142bdab70 {
// src: PC_PDB_2019 0x142aa1200: fLODTreeMipMapLODBiasINI. One definition, two functions: its dynamic initializer 0x142aa1200 and its atexit
// destructor 0x142bdab70.
SettingT<INISettingCollection> fLODTreeMipMapLODBiasINI("fLODTreeMipMapLODBias:SpeedTree", -0.75f);
}   // namespace f4m_142bdab70

// @f4 0x142bdaba0
// `dynamic atexit destructor for 'fLocalTreeMipMapLODBiasINI''
namespace f4m_142bdabb0 {
// src: PC_PDB_2019 0x142aa1270: fLocalTreeMipMapLODBiasINI. One definition, two functions: its dynamic initializer 0x142aa1270 and its atexit
// destructor 0x142bdabb0.
SettingT<INISettingCollection> fLocalTreeMipMapLODBiasINI("fLocalTreeMipMapLODBias:SpeedTree", -0.25f);
}   // namespace f4m_142bdabb0

// @f4 0x142bdac20
// `dynamic atexit destructor for 'fMaxFocusShadowMapDistance''
namespace f4m_142bdac30 {
// src: PC_PDB_2019 0x142aa1390: fMaxFocusShadowMapDistance. One definition, two functions: its dynamic initializer 0x142aa1390 and its atexit
// destructor 0x142bdac30.
SettingT<INIPrefSettingCollection> fMaxFocusShadowMapDistance("fMaxFocusShadowMapDistance:Display", 450.0f);
}   // namespace f4m_142bdac30

// @f4 0x142bdac60
// `dynamic atexit destructor for 'fPlayerFlyMountCellUpdateCustomGridCenterSpeed''
namespace f4m_142bdac70 {
// src: PC_PDB_2019 0x142aa1400: fPlayerFlyMountCellUpdateCustomGridCenterSpeed. One definition, two functions: its dynamic initializer 0x142aa1400 and its atexit
// destructor 0x142bdac70.
SettingT<INISettingCollection> fPlayerFlyMountCellUpdateCustomGridCenterSpeed("fPlayerFlyMountCellUpdateCustomGridCenterSpeed:General", 600.0f);
}   // namespace f4m_142bdac70

// @f4 0x142bdaca0
// `dynamic atexit destructor for 'fPlayerFlyMountMinSpeed''
namespace f4m_142bdacb0 {
// src: PC_PDB_2019 0x142aa1470: fPlayerFlyMountMinSpeed. One definition, two functions: its dynamic initializer 0x142aa1470 and its atexit
// destructor 0x142bdacb0.
SettingT<INISettingCollection> fPlayerFlyMountMinSpeed("fPlayerFlyMountMinSpeed:General", 0.4f);
}   // namespace f4m_142bdacb0

// @f4 0x142bdace0
// `dynamic atexit destructor for 'fScopeScissorAmount''
namespace f4m_142bdacf0 {
// src: PC_PDB_2019 0x142aa14e0: fScopeScissorAmount. One definition, two functions: its dynamic initializer 0x142aa14e0 and its atexit
// destructor 0x142bdacf0.
SettingT<INISettingCollection> fScopeScissorAmount("fScopeScissorAmount:Display", 0.3f);
}   // namespace f4m_142bdacf0

// @f4 0x142bdad20
// `dynamic atexit destructor for 'fTaskQueueBudgetMS''
namespace f4m_142bdad30 {
// src: PC_PDB_2019 0x142aa1590: fTaskQueueBudgetMS. One definition, two functions: its dynamic initializer 0x142aa1590 and its atexit
// destructor 0x142bdad30.
SettingT<INISettingCollection> fTaskQueueBudgetMS("fTaskQueueBudgetMS:General", 5.0f);
}   // namespace f4m_142bdad30

// @f4 0x142bdad60
// `dynamic atexit destructor for 'fVegetationCollisionActorBaseInfluence''
namespace f4m_142bdad70 {
// src: PC_PDB_2019 0x142aa1600: fVegetationCollisionActorBaseInfluence. One definition, two functions: its dynamic initializer 0x142aa1600 and its atexit
// destructor 0x142bdad70.
SettingT<INISettingCollection> fVegetationCollisionActorBaseInfluence("fVegetationCollisionActorBaseInfluence:General", 1.5f);
}   // namespace f4m_142bdad70

// @f4 0x142bdada0
// `dynamic atexit destructor for 'fVegetationCollisionPAMultiplier''
namespace f4m_142bdadb0 {
// src: PC_PDB_2019 0x142aa1670: fVegetationCollisionPAMultiplier. One definition, two functions: its dynamic initializer 0x142aa1670 and its atexit
// destructor 0x142bdadb0.
SettingT<INISettingCollection> fVegetationCollisionPAMultiplier("fVegetationCollisionPAMultiplier:General", 0.5f);
}   // namespace f4m_142bdadb0

// @f4 0x142bdade0
// `dynamic atexit destructor for 'fVegetationCollisionRunningAttenuation''
namespace f4m_142bdadf0 {
// src: PC_PDB_2019 0x142aa16e0: fVegetationCollisionRunningAttenuation. One definition, two functions: its dynamic initializer 0x142aa16e0 and its atexit
// destructor 0x142bdadf0.
SettingT<INISettingCollection> fVegetationCollisionRunningAttenuation("fVegetationCollisionRunningAttenuation:General", 0.2f);
}   // namespace f4m_142bdadf0

// @f4 0x142bdae20
// `dynamic atexit destructor for 'hAsyncReadPriorityThreshold''
namespace f4m_142bdae30 {
// src: PC_PDB_2019 0x142aa1750: hAsyncReadPriorityThreshold. One definition, two functions: its dynamic initializer 0x142aa1750 and its atexit
// destructor 0x142bdae30.
SettingT<INISettingCollection> hAsyncReadPriorityThreshold("hAsyncReadPriorityThreshold:Audio", (unsigned char)64);
}   // namespace f4m_142bdae30

// @f4 0x142bdae60
// `dynamic atexit destructor for 'iCameraPathFPS''
namespace f4m_142bdae70 {
// src: PC_PDB_2019 0x142aa17b0: iCameraPathFPS. One definition, two functions: its dynamic initializer 0x142aa17b0 and its atexit
// destructor 0x142bdae70.
SettingT<INISettingCollection> iCameraPathFPS("iFPS:CameraPath", 30);
}   // namespace f4m_142bdae70

// @f4 0x142bdaea0
// `dynamic atexit destructor for 'iCameraPathTake''
namespace f4m_142bdaeb0 {
// src: PC_PDB_2019 0x142aa1810: iCameraPathTake. One definition, two functions: its dynamic initializer 0x142aa1810 and its atexit
// destructor 0x142bdaeb0.
SettingT<INISettingCollection> iCameraPathTake("iTake:CameraPath", 0);
}   // namespace f4m_142bdaeb0

// @f4 0x142bdaee0
// `dynamic atexit destructor for 'iDebugTextSubPage''
namespace f4m_142bdaef0 {
// src: PC_PDB_2019 0x142aa1870: iDebugTextSubPage. One definition, two functions: its dynamic initializer 0x142aa1870 and its atexit
// destructor 0x142bdaef0.
SettingT<INISettingCollection> iDebugTextSubPage("iDebugTextSubPage:Display", 0);
}   // namespace f4m_142bdaef0

// @f4 0x142bdaf20
// `dynamic atexit destructor for 'iFPSClamp''
namespace f4m_142bdaf30 {
// src: PC_PDB_2019 0x142aa18d0: iFPSClamp. One definition, two functions: its dynamic initializer 0x142aa18d0 and its atexit
// destructor 0x142bdaf30.
SettingT<INISettingCollection> iFPSClamp("iFPSClamp:General", 0);
}   // namespace f4m_142bdaf30

// @f4 0x142bdafa0
// `dynamic atexit destructor for 'iMaxDesiredParticles''
namespace f4m_142bdafb0 {
// src: PC_PDB_2019 0x142aa1990: iMaxDesiredParticles. One definition, two functions: its dynamic initializer 0x142aa1990 and its atexit
// destructor 0x142bdafb0.
SettingT<INIPrefSettingCollection> iMaxDesiredParticles("iMaxDesired:Particles", 750);
}   // namespace f4m_142bdafb0

// @f4 0x142bdafe0
// `dynamic atexit destructor for 'iMaxJobThreads''
namespace f4m_142bdaff0 {
// src: PC_PDB_2019 0x142aa19f0: iMaxJobThreads. One definition, two functions: its dynamic initializer 0x142aa19f0 and its atexit
// destructor 0x142bdaff0.
SettingT<INISettingCollection> iMaxJobThreads("iMaxJobThreads:General", 32);
}   // namespace f4m_142bdaff0

// @f4 0x142bdb020
// `dynamic atexit destructor for 'iMultiplexDecompressionBufferSize''
namespace f4m_142bdb030 {
// src: PC_PDB_2019 0x142aa1a50: iMultiplexDecompressionBufferSize. One definition, two functions: its dynamic initializer 0x142aa1a50 and its atexit
// destructor 0x142bdb030.
SettingT<INISettingCollection> iMultiplexDecompressionBufferSize("iMultiplexDecompressionBufferSize:Archive", 65536);
}   // namespace f4m_142bdb030

// @f4 0x142bdb060
// `dynamic atexit destructor for 'iPlayerFlyMountHighQueuedRefCount''
namespace f4m_142bdb070 {
// src: PC_PDB_2019 0x142aa1ab0: iPlayerFlyMountHighQueuedRefCount. One definition, two functions: its dynamic initializer 0x142aa1ab0 and its atexit
// destructor 0x142bdb070.
SettingT<INISettingCollection> iPlayerFlyMountHighQueuedRefCount("iPlayerFlyMountHighQueuedRefCount:General", 200);
}   // namespace f4m_142bdb070

// @f4 0x142bdb0a0
// `dynamic atexit destructor for 'iPreloadPlayerFlyMountPathCellsGridSize''
namespace f4m_142bdb0b0 {
// src: PC_PDB_2019 0x142aa1b10: iPreloadPlayerFlyMountPathCellsGridSize. One definition, two functions: its dynamic initializer 0x142aa1b10 and its atexit
// destructor 0x142bdb0b0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsGridSize("iPreloadPlayerFlyMountPathCellsGridSize:General", 3);
}   // namespace f4m_142bdb0b0

// @f4 0x142bdb0e0
// `dynamic atexit destructor for 'iPreloadPlayerFlyMountPathCellsMax''
namespace f4m_142bdb0f0 {
// src: PC_PDB_2019 0x142aa1b70: iPreloadPlayerFlyMountPathCellsMax. One definition, two functions: its dynamic initializer 0x142aa1b70 and its atexit
// destructor 0x142bdb0f0.
SettingT<INISettingCollection> iPreloadPlayerFlyMountPathCellsMax("iPreloadPlayerFlyMountPathCellsMax:General", 6);
}   // namespace f4m_142bdb0f0

// @f4 0x142bdb120
// `dynamic atexit destructor for 'iRetainDirectoryStringTable''
namespace f4m_142bdb130 {
// src: PC_PDB_2019 0x142aa1bd0: iRetainDirectoryStringTable. One definition, two functions: its dynamic initializer 0x142aa1bd0 and its atexit
// destructor 0x142bdb130.
SettingT<INISettingCollection> iRetainDirectoryStringTable("iRetainDirectoryStringTable:Archive", 1);
}   // namespace f4m_142bdb130

// @f4 0x142bdb160
// `dynamic atexit destructor for 'iRetainFilenameOffsetTable''
namespace f4m_142bdb170 {
// src: PC_PDB_2019 0x142aa1c30: iRetainFilenameOffsetTable. One definition, two functions: its dynamic initializer 0x142aa1c30 and its atexit
// destructor 0x142bdb170.
SettingT<INISettingCollection> iRetainFilenameOffsetTable("iRetainFilenameOffsetTable:Archive", 1);
}   // namespace f4m_142bdb170

// @f4 0x142bdb1a0
// `dynamic atexit destructor for 'iRetainFilenameStringTable''
namespace f4m_142bdb1b0 {
// src: PC_PDB_2019 0x142aa1c90: iRetainFilenameStringTable. One definition, two functions: its dynamic initializer 0x142aa1c90 and its atexit
// destructor 0x142bdb1b0.
SettingT<INISettingCollection> iRetainFilenameStringTable("iRetainFilenameStringTable:Archive", 1);
}   // namespace f4m_142bdb1b0

// @f4 0x142bdb200
// `dynamic atexit destructor for 'pAbortText''
namespace f4m_142bdb210 {
// src: PC_PDB_2019 0x142aa1d00: pAbortText. One definition, two functions: its dynamic initializer 0x142aa1d00 and its atexit
// destructor 0x142bdb210.
SettingT<GameSettingCollection> pAbortText("sAbortText", "Abort");
}   // namespace f4m_142bdb210

// @f4 0x142bdb240
// `dynamic atexit destructor for 'pContinueText''
namespace f4m_142bdb250 {
// src: PC_PDB_2019 0x142aa1d60: pContinueText. One definition, two functions: its dynamic initializer 0x142aa1d60 and its atexit
// destructor 0x142bdb250.
SettingT<GameSettingCollection> pContinueText("sContinueText", "Continue Running Executable?");
}   // namespace f4m_142bdb250

// @f4 0x142bdb280
// `dynamic atexit destructor for 'pIgnoreText''
namespace f4m_142bdb290 {
// src: PC_PDB_2019 0x142aa1dc0: pIgnoreText. One definition, two functions: its dynamic initializer 0x142aa1dc0 and its atexit
// destructor 0x142bdb290.
SettingT<GameSettingCollection> pIgnoreText("sIgnoreText", "Ignore");
}   // namespace f4m_142bdb290

// @f4 0x142bdb2c0
// `dynamic atexit destructor for 'pNoText''
namespace f4m_142bdb2d0 {
// src: PC_PDB_2019 0x142aa1e20: pNoText. One definition, two functions: its dynamic initializer 0x142aa1e20 and its atexit
// destructor 0x142bdb2d0.
SettingT<GameSettingCollection> pNoText("sNoText", "No");
}   // namespace f4m_142bdb2d0

// @f4 0x142bdb300
// `dynamic atexit destructor for 'pOKText''
namespace f4m_142bdb310 {
// src: PC_PDB_2019 0x142aa1e80: pOKText. One definition, two functions: its dynamic initializer 0x142aa1e80 and its atexit
// destructor 0x142bdb310.
SettingT<GameSettingCollection> pOKText("sOKText", "OK");
}   // namespace f4m_142bdb310

// @f4 0x142bdb370
// `dynamic atexit destructor for 'pRetryText''
namespace f4m_142bdb380 {
// src: PC_PDB_2019 0x142aa1ef0: pRetryText. One definition, two functions: its dynamic initializer 0x142aa1ef0 and its atexit
// destructor 0x142bdb380.
SettingT<GameSettingCollection> pRetryText("sRetryText", "Retry");
}   // namespace f4m_142bdb380

// @f4 0x142bdb3b0
// `dynamic atexit destructor for 'pYesText''
namespace f4m_142bdb3c0 {
// src: PC_PDB_2019 0x142aa1f50: pYesText. One definition, two functions: its dynamic initializer 0x142aa1f50 and its atexit
// destructor 0x142bdb3c0.
SettingT<GameSettingCollection> pYesText("sYesText", "Yes");
}   // namespace f4m_142bdb3c0

// @f4 0x142bdb3f0
// `dynamic atexit destructor for 'pYesToAllText''
namespace f4m_142bdb400 {
// src: PC_PDB_2019 0x142aa1fb0: pYesToAllText. One definition, two functions: its dynamic initializer 0x142aa1fb0 and its atexit
// destructor 0x142bdb400.
SettingT<GameSettingCollection> pYesToAllText("sYesToAllText", "Yes to All");
}   // namespace f4m_142bdb400

// @f4 0x142bdb480
// `dynamic atexit destructor for 'sArchiveInvalidationFile''
namespace f4m_142bdb490 {
// src: PC_PDB_2019 0x142aa2020: sArchiveInvalidationFile. One definition, two functions: its dynamic initializer 0x142aa2020 and its atexit
// destructor 0x142bdb490.
SettingT<INISettingCollection> sArchiveInvalidationFile("sInvalidationFile:Archive", "ArchiveInvalidation.txt");
}   // namespace f4m_142bdb490

// @f4 0x142bdb4c0
// `dynamic atexit destructor for 'sAudioAPI''
namespace f4m_142bdb4d0 {
// src: PC_PDB_2019 0x142aa2080: sAudioAPI. One definition, two functions: its dynamic initializer 0x142aa2080 and its atexit
// destructor 0x142bdb4d0.
SettingT<INISettingCollection> sAudioAPI("sAudioAPI:Audio", "XAudio2");
}   // namespace f4m_142bdb4d0

// @f4 0x142bdb550
// `dynamic atexit destructor for 'sCameraOffsetID''
namespace f4m_142bdb560 {
// src: PC_PDB_2019 0x142aa2170: sCameraOffsetID. One definition, two functions: its dynamic initializer 0x142aa2170 and its atexit
// destructor 0x142bdb560.
SettingT<INISettingCollection> sCameraOffsetID("sOffsetID:CameraPath", "");
}   // namespace f4m_142bdb560

// @f4 0x142bdb590
// `dynamic atexit destructor for 'sCameraPathDir''
namespace f4m_142bdb5a0 {
// src: PC_PDB_2019 0x142aa21d0: sCameraPathDir. One definition, two functions: its dynamic initializer 0x142aa21d0 and its atexit
// destructor 0x142bdb5a0.
SettingT<INISettingCollection> sCameraPathDir("sDirectoryName:CameraPath", "TestCameraPath");
}   // namespace f4m_142bdb5a0

// @f4 0x142bdb5d0
// `dynamic atexit destructor for 'sCameraPathNif''
namespace f4m_142bdb5e0 {
// src: PC_PDB_2019 0x142aa2230: sCameraPathNif. One definition, two functions: its dynamic initializer 0x142aa2230 and its atexit
// destructor 0x142bdb5e0.
SettingT<INISettingCollection> sCameraPathNif("sNif:CameraPath", "Cameras\\CameraTest.nif");
}   // namespace f4m_142bdb5e0

// @f4 0x142bdb650
// `dynamic atexit destructor for 'sCopyProtectionMessage2''
namespace f4m_142bdb660 {
// src: PC_PDB_2019 0x142aa22f0: sCopyProtectionMessage2. One definition, two functions: its dynamic initializer 0x142aa22f0 and its atexit
// destructor 0x142bdb660.
SettingT<INISettingCollection> sCopyProtectionMessage2("sCopyProtectionMessage2:CopyProtectionStrings", "Insert the Fallout4 Disc.");
}   // namespace f4m_142bdb660

// @f4 0x142bdb690
// `dynamic atexit destructor for 'sCopyProtectionMessage''
namespace f4m_142bdb6a0 {
// src: PC_PDB_2019 0x142aa2350: sCopyProtectionMessage. One definition, two functions: its dynamic initializer 0x142aa2350 and its atexit
// destructor 0x142bdb6a0.
SettingT<INISettingCollection> sCopyProtectionMessage("sCopyProtectionMessage:CopyProtectionStrings", "Unable to find a CD-ROM/DVD drive on this computer.");
}   // namespace f4m_142bdb6a0

// @f4 0x142bdb6d0
// `dynamic atexit destructor for 'sCopyProtectionTitle2''
namespace f4m_142bdb6e0 {
// src: PC_PDB_2019 0x142aa23b0: sCopyProtectionTitle2. One definition, two functions: its dynamic initializer 0x142aa23b0 and its atexit
// destructor 0x142bdb6e0.
SettingT<INISettingCollection> sCopyProtectionTitle2("sCopyProtectionTitle2:CopyProtectionStrings", "Fallout4 Disc Not Found");
}   // namespace f4m_142bdb6e0

// @f4 0x142bdb710
// `dynamic atexit destructor for 'sCopyProtectionTitle''
namespace f4m_142bdb720 {
// src: PC_PDB_2019 0x142aa2410: sCopyProtectionTitle. One definition, two functions: its dynamic initializer 0x142aa2410 and its atexit
// destructor 0x142bdb720.
SettingT<INISettingCollection> sCopyProtectionTitle("sCopyProtectionTitle:CopyProtectionStrings", "CD-ROM Drive Not Found");
}   // namespace f4m_142bdb720

// @f4 0x142bdb750
// `dynamic atexit destructor for 'sDebugText''
namespace f4m_142bdb760 {
// src: PC_PDB_2019 0x142aa2470: sDebugText. One definition, two functions: its dynamic initializer 0x142aa2470 and its atexit
// destructor 0x142bdb760.
SettingT<INISettingCollection> sDebugText("sDebugText:Display", "VATS");
}   // namespace f4m_142bdb760

// @f4 0x142bdb7a0
// `dynamic atexit destructor for 'sEssentialFileCacheList''
namespace f4m_142bdb7b0 {
// src: PC_PDB_2019 0x142aa2500: sEssentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa2500 and its atexit
// destructor 0x142bdb7b0.
SettingT<INISettingCollection> sEssentialFileCacheList("sEssentialFileCacheList:General", "");
}   // namespace f4m_142bdb7b0

// @f4 0x142bdb7e0
// `dynamic atexit destructor for 'sFaceEmotionalIdlesAsset''
namespace f4m_142bdb7f0 {
// src: PC_PDB_2019 0x142aa2560: sFaceEmotionalIdlesAsset. One definition, two functions: its dynamic initializer 0x142aa2560 and its atexit
// destructor 0x142bdb7f0.
SettingT<INISettingCollection> sFaceEmotionalIdlesAsset("sFaceEmotionalIdlesAsset:FaceGen", "Misc\\FaceEmotions.bin");
}   // namespace f4m_142bdb7f0

// @f4 0x142bdb860
// `dynamic atexit destructor for 'sHideTexturePath''
namespace f4m_142bdb870 {
// src: PC_PDB_2019 0x142aa2620: sHideTexturePath. One definition, two functions: its dynamic initializer 0x142aa2620 and its atexit
// destructor 0x142bdb870.
SettingT<INISettingCollection> sHideTexturePath("sHideTexturePath:Display", "");
}   // namespace f4m_142bdb870

// @f4 0x142bdb8a0
// `dynamic atexit destructor for 'sMasterArchiveList''
namespace f4m_142bdb8b0 {
// src: PC_PDB_2019 0x142aa2680: sMasterArchiveList. One definition, two functions: its dynamic initializer 0x142aa2680 and its atexit
// destructor 0x142bdb8b0.
SettingT<INISettingCollection> sMasterArchiveList("sArchiveList:Archive", "");
}   // namespace f4m_142bdb8b0

// @f4 0x142bdb8e0
// `dynamic atexit destructor for 'sMissingAssetSoundFile''
namespace f4m_142bdb8f0 {
// src: PC_PDB_2019 0x142aa26e0: sMissingAssetSoundFile. One definition, two functions: its dynamic initializer 0x142aa26e0 and its atexit
// destructor 0x142bdb8f0.
SettingT<INISettingCollection> sMissingAssetSoundFile("sMissingAssetSoundFile:Audio", "");
}   // namespace f4m_142bdb8f0

// @f4 0x142bdbb30
// `dynamic atexit destructor for 'sStartingCell''
namespace f4m_142bdbb40 {
// src: PC_PDB_2019 0x142aa2a70: sStartingCell. One definition, two functions: its dynamic initializer 0x142aa2a70 and its atexit
// destructor 0x142bdbb40.
SettingT<INISettingCollection> sStartingCell("sStartingCell:General", "");
}   // namespace f4m_142bdbb40

// @f4 0x142bdbb70
// `dynamic atexit destructor for 'sStartingCellX''
namespace f4m_142bdbb80 {
// src: PC_PDB_2019 0x142aa2ad0: sStartingCellX. One definition, two functions: its dynamic initializer 0x142aa2ad0 and its atexit
// destructor 0x142bdbb80.
SettingT<INISettingCollection> sStartingCellX("sStartingCellX:General", "");
}   // namespace f4m_142bdbb80

// @f4 0x142bdbbb0
// `dynamic atexit destructor for 'sStartingCellY''
namespace f4m_142bdbbc0 {
// src: PC_PDB_2019 0x142aa2b30: sStartingCellY. One definition, two functions: its dynamic initializer 0x142aa2b30 and its atexit
// destructor 0x142bdbbc0.
SettingT<INISettingCollection> sStartingCellY("sStartingCellY:General", "");
}   // namespace f4m_142bdbbc0

// @f4 0x142bdbbf0
// `dynamic atexit destructor for 'sStartingConsoleCommand''
namespace f4m_142bdbc00 {
// src: PC_PDB_2019 0x142aa2b90: sStartingConsoleCommand. One definition, two functions: its dynamic initializer 0x142aa2b90 and its atexit
// destructor 0x142bdbc00.
SettingT<INISettingCollection> sStartingConsoleCommand("sStartingConsoleCommand:General", "");
}   // namespace f4m_142bdbc00

// @f4 0x142bdbc30
// `dynamic atexit destructor for 'sStartingWorld''
namespace f4m_142bdbc40 {
// src: PC_PDB_2019 0x142aa2bf0: sStartingWorld. One definition, two functions: its dynamic initializer 0x142aa2bf0 and its atexit
// destructor 0x142bdbc40.
SettingT<INISettingCollection> sStartingWorld("sStartingWorld:General", "");
}   // namespace f4m_142bdbc40

// @f4 0x142bdbc80
// `dynamic atexit destructor for 'sTestFile10''
namespace f4m_142bdbc90 {
// src: PC_PDB_2019 0x142aa2c80: sTestFile10. One definition, two functions: its dynamic initializer 0x142aa2c80 and its atexit
// destructor 0x142bdbc90.
SettingT<INISettingCollection> sTestFile10("sTestFile10:General", "");
}   // namespace f4m_142bdbc90

// @f4 0x142bdbcc0
// `dynamic atexit destructor for 'sTestFile1''
namespace f4m_142bdbcd0 {
// src: PC_PDB_2019 0x142aa2ce0: sTestFile1. One definition, two functions: its dynamic initializer 0x142aa2ce0 and its atexit
// destructor 0x142bdbcd0.
SettingT<INISettingCollection> sTestFile1("sTestFile1:General", "");
}   // namespace f4m_142bdbcd0

// @f4 0x142bdbd00
// `dynamic atexit destructor for 'sTestFile2''
namespace f4m_142bdbd10 {
// src: PC_PDB_2019 0x142aa2d40: sTestFile2. One definition, two functions: its dynamic initializer 0x142aa2d40 and its atexit
// destructor 0x142bdbd10.
SettingT<INISettingCollection> sTestFile2("sTestFile2:General", "");
}   // namespace f4m_142bdbd10

// @f4 0x142bdbd40
// `dynamic atexit destructor for 'sTestFile3''
namespace f4m_142bdbd50 {
// src: PC_PDB_2019 0x142aa2da0: sTestFile3. One definition, two functions: its dynamic initializer 0x142aa2da0 and its atexit
// destructor 0x142bdbd50.
SettingT<INISettingCollection> sTestFile3("sTestFile3:General", "");
}   // namespace f4m_142bdbd50

// @f4 0x142bdbd80
// `dynamic atexit destructor for 'sTestFile4''
namespace f4m_142bdbd90 {
// src: PC_PDB_2019 0x142aa2e00: sTestFile4. One definition, two functions: its dynamic initializer 0x142aa2e00 and its atexit
// destructor 0x142bdbd90.
SettingT<INISettingCollection> sTestFile4("sTestFile4:General", "");
}   // namespace f4m_142bdbd90

// @f4 0x142bdbdc0
// `dynamic atexit destructor for 'sTestFile5''
namespace f4m_142bdbdd0 {
// src: PC_PDB_2019 0x142aa2e60: sTestFile5. One definition, two functions: its dynamic initializer 0x142aa2e60 and its atexit
// destructor 0x142bdbdd0.
SettingT<INISettingCollection> sTestFile5("sTestFile5:General", "");
}   // namespace f4m_142bdbdd0

// @f4 0x142bdbe00
// `dynamic atexit destructor for 'sTestFile6''
namespace f4m_142bdbe10 {
// src: PC_PDB_2019 0x142aa2ec0: sTestFile6. One definition, two functions: its dynamic initializer 0x142aa2ec0 and its atexit
// destructor 0x142bdbe10.
SettingT<INISettingCollection> sTestFile6("sTestFile6:General", "");
}   // namespace f4m_142bdbe10

// @f4 0x142bdbe40
// `dynamic atexit destructor for 'sTestFile7''
namespace f4m_142bdbe50 {
// src: PC_PDB_2019 0x142aa2f20: sTestFile7. One definition, two functions: its dynamic initializer 0x142aa2f20 and its atexit
// destructor 0x142bdbe50.
SettingT<INISettingCollection> sTestFile7("sTestFile7:General", "");
}   // namespace f4m_142bdbe50

// @f4 0x142bdbe80
// `dynamic atexit destructor for 'sTestFile8''
namespace f4m_142bdbe90 {
// src: PC_PDB_2019 0x142aa2f80: sTestFile8. One definition, two functions: its dynamic initializer 0x142aa2f80 and its atexit
// destructor 0x142bdbe90.
SettingT<INISettingCollection> sTestFile8("sTestFile8:General", "");
}   // namespace f4m_142bdbe90

// @f4 0x142bdbec0
// `dynamic atexit destructor for 'sTestFile9''
namespace f4m_142bdbed0 {
// src: PC_PDB_2019 0x142aa2fe0: sTestFile9. One definition, two functions: its dynamic initializer 0x142aa2fe0 and its atexit
// destructor 0x142bdbed0.
SettingT<INISettingCollection> sTestFile9("sTestFile9:General", "");
}   // namespace f4m_142bdbed0

// @f4 0x142bdbf00
// `dynamic atexit destructor for 'sUnessentialFileCacheList''
namespace f4m_142bdbf10 {
// src: PC_PDB_2019 0x142aa3040: sUnessentialFileCacheList. One definition, two functions: its dynamic initializer 0x142aa3040 and its atexit
// destructor 0x142bdbf10.
SettingT<INISettingCollection> sUnessentialFileCacheList("sUnessentialFileCacheList:General", "");
}   // namespace f4m_142bdbf10

// @f4 0x142bdbff0
// `dynamic atexit destructor for 'uESMPageCacheMaxPageCount''
namespace f4m_142bdc000 {
// src: PC_PDB_2019 0x142aa30f0: uESMPageCacheMaxPageCount. One definition, two functions: its dynamic initializer 0x142aa30f0 and its atexit
// destructor 0x142bdc000.
SettingT<INISettingCollection> uESMPageCacheMaxPageCount("uESMPageCacheMaxPageCount:General", 5000u);
}   // namespace f4m_142bdc000

// @f4 0x142bdc030
// `dynamic atexit destructor for 'uMaxSizeForCachedSound''
namespace f4m_142bdc040 {
// src: PC_PDB_2019 0x142aa3150: uMaxSizeForCachedSound. One definition, two functions: its dynamic initializer 0x142aa3150 and its atexit
// destructor 0x142bdc040.
SettingT<INISettingCollection> uMaxSizeForCachedSound("uMaxSizeForCachedSound:Audio", 262144u);
}   // namespace f4m_142bdc040

// @f4 0x142bdc070
// `dynamic atexit destructor for 'uStreamingThreshold''
namespace f4m_142bdc080 {
// src: PC_PDB_2019 0x142aa31b0: uStreamingThreshold. One definition, two functions: its dynamic initializer 0x142aa31b0 and its atexit
// destructor 0x142bdc080.
SettingT<INISettingCollection> uStreamingThreshold("uStreamingThreshold:Audio", 4194304u);
}   // namespace f4m_142bdc080

// @f4 0x142bdc0b0
// `dynamic atexit destructor for 'uiAudioHWThread''
namespace f4m_142bdc0c0 {
// src: PC_PDB_2019 0x142aa3210: uiAudioHWThread. One definition, two functions: its dynamic initializer 0x142aa3210 and its atexit
// destructor 0x142bdc0c0.
SettingT<INISettingCollection> uiAudioHWThread("uiAudioHWThread:Audio", 2u);
}   // namespace f4m_142bdc0c0

// @f4 0x142bdc0f0
// `dynamic atexit destructor for 'uiInitialCacheSize''
namespace f4m_142bdc100 {
// src: PC_PDB_2019 0x142aa3270: uiInitialCacheSize. One definition, two functions: its dynamic initializer 0x142aa3270 and its atexit
// destructor 0x142bdc100.
SettingT<INISettingCollection> uiInitialCacheSize("uiInitialCacheSize:Audio", 1048576u);
}   // namespace f4m_142bdc100

// @f4 0x142bdc130
// `dynamic atexit destructor for 'uiMaxAudioCacheSize''
namespace f4m_142bdc140 {
// src: PC_PDB_2019 0x142aa32d0: uiMaxAudioCacheSize. One definition, two functions: its dynamic initializer 0x142aa32d0 and its atexit
// destructor 0x142bdc140.
SettingT<INISettingCollection> uiMaxAudioCacheSize("uiMaxAudioCacheSize:Audio", 2097152u);
}   // namespace f4m_142bdc140
