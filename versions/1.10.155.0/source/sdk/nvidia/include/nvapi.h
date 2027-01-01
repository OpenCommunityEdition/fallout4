#pragma once
#include <windows.h>

struct NVDX_ObjectHandle__;
struct NV_HCLONE_NODE_V1;
struct NV_HCLONE_PATH_V1;
struct NvLogicalGpuHandle__;
struct NvPhysicalGpuHandle__;
struct NvSBox;
struct NvVioHandle__;
struct _NV_COLOR_RGB;
struct _NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO_V1;
struct _NV_DISPLAYCONFIG_PATH_TARGET_INFO_V1;
struct _NV_DISPLAYCONFIG_PATH_TARGET_INFO_V2;
struct _NV_DISPLAYCONFIG_SOURCE_MODE_INFO_V1;
struct _NV_DP_NODE_INFO;

struct _NV_RECT {
    unsigned long left;  // 0x0
    unsigned long top;  // 0x4
    unsigned long right;  // 0x8
    unsigned long bottom;  // 0xc
};

struct NvDisplayHandle__ {
    int unused;  // 0x0
};

struct NvMonitorHandle__ {
    int unused;  // 0x0
};

struct NvUnAttachedDisplayHandle__ {
    int unused;  // 0x0
};

struct NvLogicalGpuHandle__ {
    int unused;  // 0x0
};

struct NvPhysicalGpuHandle__ {
    int unused;  // 0x0
};

struct NvEventHandle__ {
    int unused;  // 0x0
};

struct NvVisualComputingDeviceHandle__ {
    int unused;  // 0x0
};

struct NvHICHandle__ {
    int unused;  // 0x0
};

struct NvGSyncDeviceHandle__ {
    int unused;  // 0x0
};

struct NvVioHandle__ {
    int unused;  // 0x0
};

struct NvTransitionHandle__ {
    int unused;  // 0x0
};

struct NvAudioHandle__ {
    int unused;  // 0x0
};

struct Nv3DVPContextHandle__ {
    int unused;  // 0x0
};

struct Nv3DVPTransceiverHandle__ {
    int unused;  // 0x0
};

struct Nv3DVPGlassesHandle__ {
    int unused;  // 0x0
};

struct NvSourceHandle__ {
    int unused;  // 0x0
};

struct NvTargetHandle__ {
    int unused;  // 0x0
};

struct NVDX_SwapChainHandle__ {
    int unused;  // 0x0
};

struct NvSBox {
    int sX;  // 0x0
    int sY;  // 0x4
    int sWidth;  // 0x8
    int sHeight;  // 0xc
};

struct NvGUID {
    unsigned long data1;  // 0x0
    unsigned short data2;  // 0x4
    unsigned short data3;  // 0x6
    unsigned char data4[8];  // 0x8
};

enum _NvAPI_Status {
    NVAPI_OK,
    NVAPI_ERROR = -1,
    NVAPI_LIBRARY_NOT_FOUND = -2,
    NVAPI_NO_IMPLEMENTATION = -3,
    NVAPI_API_NOT_INITIALIZED = -4,
    NVAPI_INVALID_ARGUMENT = -5,
    NVAPI_NVIDIA_DEVICE_NOT_FOUND = -6,
    NVAPI_END_ENUMERATION = -7,
    NVAPI_INVALID_HANDLE = -8,
    NVAPI_INCOMPATIBLE_STRUCT_VERSION = -9,
    NVAPI_HANDLE_INVALIDATED = -10,
    NVAPI_OPENGL_CONTEXT_NOT_CURRENT = -11,
    NVAPI_INVALID_POINTER = -14,
    NVAPI_NO_GL_EXPERT = -12,
    NVAPI_INSTRUMENTATION_DISABLED = -13,
    NVAPI_NO_GL_NSIGHT = -15,
    NVAPI_EXPECTED_LOGICAL_GPU_HANDLE = -100,
    NVAPI_EXPECTED_PHYSICAL_GPU_HANDLE = -101,
    NVAPI_EXPECTED_DISPLAY_HANDLE = -102,
    NVAPI_INVALID_COMBINATION = -103,
    NVAPI_NOT_SUPPORTED = -104,
    NVAPI_PORTID_NOT_FOUND = -105,
    NVAPI_EXPECTED_UNATTACHED_DISPLAY_HANDLE = -106,
    NVAPI_INVALID_PERF_LEVEL = -107,
    NVAPI_DEVICE_BUSY = -108,
    NVAPI_NV_PERSIST_FILE_NOT_FOUND = -109,
    NVAPI_PERSIST_DATA_NOT_FOUND = -110,
    NVAPI_EXPECTED_TV_DISPLAY = -111,
    NVAPI_EXPECTED_TV_DISPLAY_ON_DCONNECTOR = -112,
    NVAPI_NO_ACTIVE_SLI_TOPOLOGY = -113,
    NVAPI_SLI_RENDERING_MODE_NOTALLOWED = -114,
    NVAPI_EXPECTED_DIGITAL_FLAT_PANEL = -115,
    NVAPI_ARGUMENT_EXCEED_MAX_SIZE = -116,
    NVAPI_DEVICE_SWITCHING_NOT_ALLOWED = -117,
    NVAPI_TESTING_CLOCKS_NOT_SUPPORTED = -118,
    NVAPI_UNKNOWN_UNDERSCAN_CONFIG = -119,
    NVAPI_TIMEOUT_RECONFIGURING_GPU_TOPO = -120,
    NVAPI_DATA_NOT_FOUND = -121,
    NVAPI_EXPECTED_ANALOG_DISPLAY = -122,
    NVAPI_NO_VIDLINK = -123,
    NVAPI_REQUIRES_REBOOT = -124,
    NVAPI_INVALID_HYBRID_MODE = -125,
    NVAPI_MIXED_TARGET_TYPES = -126,
    NVAPI_SYSWOW64_NOT_SUPPORTED = -127,
    NVAPI_IMPLICIT_SET_GPU_TOPOLOGY_CHANGE_NOT_ALLOWED = -128,
    NVAPI_REQUEST_USER_TO_CLOSE_NON_MIGRATABLE_APPS = -129,
    NVAPI_OUT_OF_MEMORY = -130,
    NVAPI_WAS_STILL_DRAWING = -131,
    NVAPI_FILE_NOT_FOUND = -132,
    NVAPI_TOO_MANY_UNIQUE_STATE_OBJECTS = -133,
    NVAPI_INVALID_CALL = -134,
    NVAPI_D3D10_1_LIBRARY_NOT_FOUND = -135,
    NVAPI_FUNCTION_NOT_FOUND = -136,
    NVAPI_INVALID_USER_PRIVILEGE = -137,
    NVAPI_EXPECTED_NON_PRIMARY_DISPLAY_HANDLE = -138,
    NVAPI_EXPECTED_COMPUTE_GPU_HANDLE = -139,
    NVAPI_STEREO_NOT_INITIALIZED = -140,
    NVAPI_STEREO_REGISTRY_ACCESS_FAILED = -141,
    NVAPI_STEREO_REGISTRY_PROFILE_TYPE_NOT_SUPPORTED = -142,
    NVAPI_STEREO_REGISTRY_VALUE_NOT_SUPPORTED = -143,
    NVAPI_STEREO_NOT_ENABLED = -144,
    NVAPI_STEREO_NOT_TURNED_ON = -145,
    NVAPI_STEREO_INVALID_DEVICE_INTERFACE = -146,
    NVAPI_STEREO_PARAMETER_OUT_OF_RANGE = -147,
    NVAPI_STEREO_FRUSTUM_ADJUST_MODE_NOT_SUPPORTED = -148,
    NVAPI_TOPO_NOT_POSSIBLE = -149,
    NVAPI_MODE_CHANGE_FAILED = -150,
    NVAPI_D3D11_LIBRARY_NOT_FOUND = -151,
    NVAPI_INVALID_ADDRESS = -152,
    NVAPI_STRING_TOO_SMALL = -153,
    NVAPI_MATCHING_DEVICE_NOT_FOUND = -154,
    NVAPI_DRIVER_RUNNING = -155,
    NVAPI_DRIVER_NOTRUNNING = -156,
    NVAPI_ERROR_DRIVER_RELOAD_REQUIRED = -157,
    NVAPI_SET_NOT_ALLOWED = -158,
    NVAPI_ADVANCED_DISPLAY_TOPOLOGY_REQUIRED = -159,
    NVAPI_SETTING_NOT_FOUND = -160,
    NVAPI_SETTING_SIZE_TOO_LARGE = -161,
    NVAPI_TOO_MANY_SETTINGS_IN_PROFILE = -162,
    NVAPI_PROFILE_NOT_FOUND = -163,
    NVAPI_PROFILE_NAME_IN_USE = -164,
    NVAPI_PROFILE_NAME_EMPTY = -165,
    NVAPI_EXECUTABLE_NOT_FOUND = -166,
    NVAPI_EXECUTABLE_ALREADY_IN_USE = -167,
    NVAPI_DATATYPE_MISMATCH = -168,
    NVAPI_PROFILE_REMOVED = -169,
    NVAPI_UNREGISTERED_RESOURCE = -170,
    NVAPI_ID_OUT_OF_RANGE = -171,
    NVAPI_DISPLAYCONFIG_VALIDATION_FAILED = -172,
    NVAPI_DPMST_CHANGED = -173,
    NVAPI_INSUFFICIENT_BUFFER = -174,
    NVAPI_ACCESS_DENIED = -175,
    NVAPI_MOSAIC_NOT_ACTIVE = -176,
    NVAPI_SHARE_RESOURCE_RELOCATED = -177,
    NVAPI_REQUEST_USER_TO_DISABLE_DWM = -178,
    NVAPI_D3D_DEVICE_LOST = -179,
    NVAPI_INVALID_CONFIGURATION = -180,
    NVAPI_STEREO_HANDSHAKE_NOT_DONE = -181,
    NVAPI_EXECUTABLE_PATH_IS_AMBIGUOUS = -182,
    NVAPI_DEFAULT_STEREO_PROFILE_IS_NOT_DEFINED = -183,
    NVAPI_DEFAULT_STEREO_PROFILE_DOES_NOT_EXIST = -184,
    NVAPI_CLUSTER_ALREADY_EXISTS = -185,
    NVAPI_DPMST_DISPLAY_ID_EXPECTED = -186,
    NVAPI_INVALID_DISPLAY_ID = -187,
    NVAPI_STREAM_IS_OUT_OF_SYNC = -188,
    NVAPI_INCOMPATIBLE_AUDIO_DRIVER = -189,
    NVAPI_VALUE_ALREADY_SET = -190,
    NVAPI_TIMEOUT = -191,
    NVAPI_GPU_WORKSTATION_FEATURE_INCOMPLETE = -192,
    NVAPI_STEREO_INIT_ACTIVATION_NOT_DONE = -193,
    NVAPI_SYNC_NOT_ACTIVE = -194,
    NVAPI_SYNC_MASTER_NOT_FOUND = -195,
    NVAPI_INVALID_SYNC_TOPOLOGY = -196,
    NVAPI_ECID_SIGN_ALGO_UNSUPPORTED = -197,
    NVAPI_ECID_KEY_VERIFICATION_FAILED = -198,
    NVAPI_FIRMWARE_OUT_OF_DATE = -199,
    NVAPI_FIRMWARE_REVISION_NOT_SUPPORTED = -200,
    NVAPI_LICENSE_CALLER_AUTHENTICATION_FAILED = -201,
};

enum _NV_DP_LINK_RATE {
    NV_DP_1_62GBPS = 6,
    NV_DP_2_70GBPS = 10,
    NV_DP_5_40GBPS = 20,
};

enum _NV_DP_LANE_COUNT {
    NV_DP_1_LANE = 1,
    NV_DP_2_LANE,
    NV_DP_4_LANE = 4,
};

enum _NV_DP_COLOR_FORMAT {
    NV_DP_COLOR_FORMAT_RGB,
    NV_DP_COLOR_FORMAT_YCbCr422,
    NV_DP_COLOR_FORMAT_YCbCr444,
};

enum _NV_DP_COLORIMETRY {
    NV_DP_COLORIMETRY_RGB,
    NV_DP_COLORIMETRY_YCbCr_ITU601,
    NV_DP_COLORIMETRY_YCbCr_ITU709,
};

enum _NV_DP_DYNAMIC_RANGE {
    NV_DP_DYNAMIC_RANGE_VESA,
    NV_DP_DYNAMIC_RANGE_CEA,
};

enum _NV_DP_BPC {
    NV_DP_BPC_DEFAULT,
    NV_DP_BPC_6,
    NV_DP_BPC_8,
    NV_DP_BPC_10,
    NV_DP_BPC_12,
    NV_DP_BPC_16,
};

struct _NV_DP_ADDRESS {
    unsigned long hopCount;  // 0x0
    unsigned long hop[15];  // 0x4
};

enum _NV_DP_NODE_TYPE {
    NV_DP_NODE_TYPE_UNKNOWN = -1,
    NV_DP_NODE_TYPE_DP,
    NV_DP_NODE_TYPE_HDMI,
    NV_DP_NODE_TYPE_DVI,
    NV_DP_NODE_TYPE_VGA,
};

struct NV_DP_NODE_FLAGS {
    unsigned __int64 isOsVisible : 1;  // 0x0
    unsigned __int64 isStreamCloned : 1;  // 0x0
    unsigned __int64 reservedDD : 30;  // 0x0
    unsigned __int64 isMultistream : 1;  // 0x0
    unsigned __int64 isVideoSink : 1;  // 0x0
    unsigned __int64 isAudioSink : 1;  // 0x0
    unsigned __int64 isLoop : 1;  // 0x0
    unsigned __int64 isRedundant : 1;  // 0x0
    unsigned __int64 isMustDisconnect : 1;  // 0x0
    unsigned __int64 isZombie : 1;  // 0x0
    unsigned __int64 isCableOk : 1;  // 0x0
    unsigned __int64 isPowerSuspended : 1;  // 0x0
    unsigned __int64 isActive : 1;  // 0x0
    unsigned __int64 isHdcpCapable : 1;  // 0x0
    unsigned __int64 isPathHdcpCapable : 1;  // 0x0
    unsigned __int64 isHdcpActive : 1;  // 0x0
    unsigned __int64 isRevoked : 1;  // 0x0
    unsigned __int64 reservedLibrary : 18;  // 0x0
};

struct _NV_DP_BRANCH_DEVICE_PORTS_INFO {
    unsigned short validPortsMask;  // 0x0
    unsigned short inputPortsMask;  // 0x2
    unsigned short internalPortsMask;  // 0x4
};

struct _NV_DP_NODE_INFO {
    unsigned long version;  // 0x0
    unsigned long displayId;  // 0x4
    _NV_DP_BRANCH_DEVICE_PORTS_INFO branchDevicePortsInfo;  // 0x8
    _NV_DP_ADDRESS auxAddress;  // 0x10
    NvGUID guid;  // 0x50
    NV_DP_NODE_FLAGS flags;  // 0x60
    _NV_DP_NODE_TYPE nodeType;  // 0x68
};

struct NV_EDID_V1 {
    unsigned long version;  // 0x0
    unsigned char EDID_Data[256];  // 0x4
};

struct NV_EDID_V2 {
    unsigned long version;  // 0x0
    unsigned char EDID_Data[256];  // 0x4
    unsigned long sizeofEDID;  // 0x104
};

struct NV_EDID_V3 {
    unsigned long version;  // 0x0
    unsigned char EDID_Data[256];  // 0x4
    unsigned long sizeofEDID;  // 0x104
    unsigned long edidId;  // 0x108
    unsigned long offset;  // 0x10c
};

enum _NV_GPU_CONNECTOR_TYPE {
    NVAPI_GPU_CONNECTOR_VGA_15_PIN,
    NVAPI_GPU_CONNECTOR_TV_COMPOSITE = 16,
    NVAPI_GPU_CONNECTOR_TV_SVIDEO,
    NVAPI_GPU_CONNECTOR_TV_HDTV_COMPONENT = 19,
    NVAPI_GPU_CONNECTOR_TV_SCART,
    NVAPI_GPU_CONNECTOR_TV_COMPOSITE_SCART_ON_EIAJ4120 = 22,
    NVAPI_GPU_CONNECTOR_TV_HDTV_EIAJ4120,
    NVAPI_GPU_CONNECTOR_PC_POD_HDTV_YPRPB,
    NVAPI_GPU_CONNECTOR_PC_POD_SVIDEO,
    NVAPI_GPU_CONNECTOR_PC_POD_COMPOSITE,
    NVAPI_GPU_CONNECTOR_DVI_I_TV_SVIDEO = 32,
    NVAPI_GPU_CONNECTOR_DVI_I_TV_COMPOSITE,
    NVAPI_GPU_CONNECTOR_DVI_I = 48,
    NVAPI_GPU_CONNECTOR_DVI_D,
    NVAPI_GPU_CONNECTOR_ADC,
    NVAPI_GPU_CONNECTOR_LFH_DVI_I_1 = 56,
    NVAPI_GPU_CONNECTOR_LFH_DVI_I_2,
    NVAPI_GPU_CONNECTOR_SPWG = 64,
    NVAPI_GPU_CONNECTOR_OEM,
    NVAPI_GPU_CONNECTOR_DISPLAYPORT_EXTERNAL = 70,
    NVAPI_GPU_CONNECTOR_DISPLAYPORT_INTERNAL,
    NVAPI_GPU_CONNECTOR_DISPLAYPORT_MINI_EXT,
    NVAPI_GPU_CONNECTOR_HDMI_A = 97,
    NVAPI_GPU_CONNECTOR_HDMI_C_MINI = 99,
    NVAPI_GPU_CONNECTOR_LFH_DISPLAYPORT_1,
    NVAPI_GPU_CONNECTOR_LFH_DISPLAYPORT_2,
    NVAPI_GPU_CONNECTOR_VIRTUAL_WFD = 112,
    NVAPI_GPU_CONNECTOR_UNKNOWN = -1,
};

enum _NV_GPU_CONNECTOR_PLATFORM {
    NVAPI_GPU_CONNECTOR_PLATFORM_DEFAULT_ADD_IN_CARD,
    NVAPI_GPU_CONNECTOR_PLATFORM_TWO_PLATE_ADD_IN_CARD,
    NVAPI_GPU_CONNECTOR_PLATFORM_MOBILE_ADD_IN_CARD = 8,
    NVAPI_GPU_CONNECTOR_PLATFORM_MOBILE_BACK = 16,
    NVAPI_GPU_CONNECTOR_PLATFORM_MOBILE_BACK_LEFT,
    NVAPI_GPU_CONNECTOR_PLATFORM_MOBILE_BACK_DOCK = 24,
    NVAPI_GPU_CONNECTOR_PLATFORM_MAINBOARD_DEFAULT = 32,
    NVAPI_GPU_CONNECTOR_PLATFORM_UNKNOWN = -1,
};

struct NV_GPU_CONNECTOR_DATA {
    _NV_GPU_CONNECTOR_TYPE type;  // 0x0
    unsigned long locationIndex;  // 0x4
};

struct _NV_GPU_CONNECTOR_INFO_V1 {
    unsigned long version;  // 0x0
    _NV_GPU_CONNECTOR_PLATFORM connectorPlatform;  // 0x4
    unsigned long connectorCount;  // 0x8
    NV_GPU_CONNECTOR_DATA connector[4];  // 0xc
};

enum _NV_DISPLAY_TV_FORMAT {
    NV_DISPLAY_TV_FORMAT_NONE,
    NV_DISPLAY_TV_FORMAT_SD_NTSCM,
    NV_DISPLAY_TV_FORMAT_SD_NTSCJ,
    NV_DISPLAY_TV_FORMAT_SD_PALM = 4,
    NV_DISPLAY_TV_FORMAT_SD_PALBDGH = 8,
    NV_DISPLAY_TV_FORMAT_SD_PALN = 16,
    NV_DISPLAY_TV_FORMAT_SD_PALNC = 32,
    NV_DISPLAY_TV_FORMAT_SD_576i = 256,
    NV_DISPLAY_TV_FORMAT_SD_480i = 512,
    NV_DISPLAY_TV_FORMAT_ED_480p = 0x400,
    NV_DISPLAY_TV_FORMAT_ED_576p = 0x800,
    NV_DISPLAY_TV_FORMAT_HD_720p = 0x1000,
    NV_DISPLAY_TV_FORMAT_HD_1080i = 0x2000,
    NV_DISPLAY_TV_FORMAT_HD_1080p = 0x4000,
    NV_DISPLAY_TV_FORMAT_HD_720p50 = 0x8000,
    NV_DISPLAY_TV_FORMAT_HD_1080p24 = 0x10000,
    NV_DISPLAY_TV_FORMAT_HD_1080i50 = 0x20000,
    NV_DISPLAY_TV_FORMAT_HD_1080p50 = 0x40000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp30 = 0x80000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp30_3840 = 0x80000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp25 = 0x100000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp25_3840 = 0x100000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp24 = 0x200000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp24_3840 = 0x200000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp24_SMPTE = 0x400000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp50_3840 = 0x800000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp60_3840 = 0x900000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp30_4096 = 0xa00000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp25_4096 = 0xb00000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp24_4096 = 0xc00000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp50_4096 = 0xd00000,
    NV_DISPLAY_TV_FORMAT_UHD_4Kp60_4096 = 0xe00000,
    NV_DISPLAY_TV_FORMAT_SD_OTHER = 0x1000000,
    NV_DISPLAY_TV_FORMAT_ED_OTHER = 0x2000000,
    NV_DISPLAY_TV_FORMAT_HD_OTHER = 0x4000000,
    NV_DISPLAY_TV_FORMAT_ANY = -2147483648,
};

struct NV_DISPLAY_TV_OUTPUT_INFO {
    unsigned long version;  // 0x0
    unsigned long supportedFormats;  // 0x4
    _NV_DISPLAY_TV_FORMAT currentFormat;  // 0x8
    _NV_GPU_CONNECTOR_TYPE currentConnector;  // 0xc
};

enum _NV_TARGET_VIEW_MODE {
    NV_VIEW_MODE_STANDARD,
    NV_VIEW_MODE_CLONE,
    NV_VIEW_MODE_HSPAN,
    NV_VIEW_MODE_VSPAN,
    NV_VIEW_MODE_DUALVIEW,
    NV_VIEW_MODE_MULTIVIEW,
};

enum _NV_SCALING {
    NV_SCALING_DEFAULT,
    NV_SCALING_GPU_SCALING_TO_CLOSEST,
    NV_SCALING_GPU_SCALING_TO_NATIVE,
    NV_SCALING_GPU_SCANOUT_TO_NATIVE,
    NV_SCALING_GPU_SCALING_TO_ASPECT_SCANOUT_TO_NATIVE = 5,
    NV_SCALING_GPU_SCALING_TO_ASPECT_SCANOUT_TO_CLOSEST,
    NV_SCALING_GPU_SCANOUT_TO_CLOSEST,
    NV_SCALING_MONITOR_SCALING = 1,
    NV_SCALING_ADAPTER_SCALING,
    NV_SCALING_CENTERED,
    NV_SCALING_ASPECT_SCALING = 5,
    NV_SCALING_CUSTOMIZED = 255,
};

enum _NV_ROTATE {
    NV_ROTATE_0,
    NV_ROTATE_90,
    NV_ROTATE_180,
    NV_ROTATE_270,
    NV_ROTATE_IGNORED,
};

enum _NV_FORMAT {
    NV_FORMAT_UNKNOWN,
    NV_FORMAT_P8 = 41,
    NV_FORMAT_R5G6B5 = 23,
    NV_FORMAT_A8R8G8B8 = 21,
    NV_FORMAT_A16B16G16R16F = 113,
    NV_FORMAT_R8G8B8 = 20,
    NV_FORMAT_X8R8G8B8 = 22,
    NV_FORMAT_X1R5G5B5 = 24,
    NV_FORMAT_A1R5G5B5,
    NV_FORMAT_A4R4G4B4,
    NV_FORMAT_R3G3B2,
    NV_FORMAT_A8,
    NV_FORMAT_A8R3G3B2,
    NV_FORMAT_X4R4G4B4,
    NV_FORMAT_A2B10G10R10,
    NV_FORMAT_A8B8G8R8,
    NV_FORMAT_X8B8G8R8,
    NV_FORMAT_G16R16,
    NV_FORMAT_A2R10G10B10,
    NV_FORMAT_A16B16G16R16,
    NV_FORMAT_A8P8 = 40,
    NV_FORMAT_L8 = 50,
    NV_FORMAT_A8L8,
    NV_FORMAT_A4L4,
    NV_FORMAT_V8U8 = 60,
    NV_FORMAT_L6V5U5,
    NV_FORMAT_X8L8V8U8,
    NV_FORMAT_Q8W8V8U8,
    NV_FORMAT_V16U16,
    NV_FORMAT_W11V11U10,
    NV_FORMAT_A2W10V10U10 = 67,
    NV_FORMAT_UYVY = 0x59565955,
    NV_FORMAT_R8G8_B8G8 = 0x47424752,
    NV_FORMAT_YUY2 = 0x32595559,
    NV_FORMAT_G8R8_G8B8 = 0x42475247,
    NV_FORMAT_DXT1 = 0x31545844,
    NV_FORMAT_DXT2 = 0x32545844,
    NV_FORMAT_DXT3 = 0x33545844,
    NV_FORMAT_DXT4 = 0x34545844,
    NV_FORMAT_DXT5 = 0x35545844,
    NV_FORMAT_D16_LOCKABLE = 70,
    NV_FORMAT_D32,
    NV_FORMAT_D15S1 = 73,
    NV_FORMAT_D24S8 = 75,
    NV_FORMAT_D24X8 = 77,
    NV_FORMAT_D24X4S4 = 79,
    NV_FORMAT_D16,
    NV_FORMAT_D32F_LOCKABLE = 82,
    NV_FORMAT_D24FS8,
    NV_FORMAT_D32_LOCKABLE,
    NV_FORMAT_S8_LOCKABLE,
    NV_FORMAT_S1D15 = 72,
    NV_FORMAT_S8D24 = 74,
    NV_FORMAT_X8D24 = 76,
    NV_FORMAT_X4S4D24 = 78,
    NV_FORMAT_L16 = 81,
    NV_FORMAT_VERTEXDATA = 100,
    NV_FORMAT_INDEX16,
    NV_FORMAT_INDEX32,
    NV_FORMAT_Q16W16V16U16 = 110,
    NV_FORMAT_R16F,
    NV_FORMAT_G16R16F,
    NV_FORMAT_R32F = 114,
    NV_FORMAT_G32R32F,
    NV_FORMAT_A32B32G32R32F,
    NV_FORMAT_CxV8U8,
    NV_FORMAT_A1,
};

enum _NV_CONNECTOR {
    NV_CONN_AUTO,
};

struct NV_VIEWPORTF {
    float x;  // 0x0
    float y;  // 0x4
    float w;  // 0x8
    float h;  // 0xc
};

enum _NV_TIMING_OVERRIDE {
    NV_TIMING_OVERRIDE_CURRENT,
    NV_TIMING_OVERRIDE_AUTO,
    NV_TIMING_OVERRIDE_EDID,
    NV_TIMING_OVERRIDE_DMT,
    NV_TIMING_OVERRIDE_DMT_RB,
    NV_TIMING_OVERRIDE_CVT,
    NV_TIMING_OVERRIDE_CVT_RB,
    NV_TIMING_OVERRIDE_GTF,
    NV_TIMING_OVERRIDE_EIA861,
    NV_TIMING_OVERRIDE_ANALOG_TV,
    NV_TIMING_OVERRIDE_CUST,
    NV_TIMING_OVERRIDE_NV_PREDEFINED,
    NV_TIMING_OVERRIDE_NV_PSF = 11,
    NV_TIMING_OVERRIDE_NV_ASPR,
    NV_TIMING_OVERRIDE_SDI,
    NV_TIMING_OVRRIDE_MAX,
};

struct tagNV_TIMINGEXT {
    unsigned long flag;  // 0x0
    unsigned short rr;  // 0x4
    unsigned long rrx1k;  // 0x8
    unsigned long aspect;  // 0xc
    unsigned short rep;  // 0x10
    unsigned long status;  // 0x14
    unsigned char name[40];  // 0x18
};

struct _NV_TIMING {
    unsigned short HVisible;  // 0x0
    unsigned short HBorder;  // 0x2
    unsigned short HFrontPorch;  // 0x4
    unsigned short HSyncWidth;  // 0x6
    unsigned short HTotal;  // 0x8
    unsigned char HSyncPol;  // 0xa
    unsigned short VVisible;  // 0xc
    unsigned short VBorder;  // 0xe
    unsigned short VFrontPorch;  // 0x10
    unsigned short VSyncWidth;  // 0x12
    unsigned short VTotal;  // 0x14
    unsigned char VSyncPol;  // 0x16
    unsigned short interlaced;  // 0x18
    unsigned long pclk;  // 0x1c
    tagNV_TIMINGEXT etc;  // 0x20
};

enum _NVAPI_TIMING_TYPE {
    NV_TIMING_TYPE_DMT = 1,
    NV_TIMING_TYPE_GTF,
    NV_TIMING_TYPE_ASPR,
    NV_TIMING_TYPE_NTSC_TV,
    NV_TIMING_TYPE_PAL_TV,
    NV_TIMING_TYPE_CVT,
    NV_TIMING_TYPE_CVT_RB,
    NV_TIMING_TYPE_CUST,
    NV_TIMING_TYPE_EDID_DTD,
    NV_TIMING_TYPE_EDID_STD,
    NV_TIMING_TYPE_EDID_EST,
    NV_TIMING_TYPE_EDID_CVT,
    NV_TIMING_TYPE_EDID_861ST,
    NV_TIMING_TYPE_NV_PREDEFINED,
    NV_TIMING_TYPE_DMT_RB,
    NV_TIMING_TYPE_EDID_EXT_DTD,
    NV_TIMING_TYPE_SDTV,
    NV_TIMING_TYPE_HDTV,
};

struct NV_DISP_PATH_V1 {
    unsigned long version;  // 0x0
    unsigned long device;  // 0x4
    _NV_GPU_CONNECTOR_TYPE connector;  // 0x8
    unsigned long srcID;  // 0xc
    unsigned long srcImportance;  // 0x10
    unsigned long width;  // 0x14
    unsigned long height;  // 0x18
    unsigned long depth;  // 0x1c
    _NV_ROTATE rotation;  // 0x20
    _NV_FORMAT colorFormat;  // 0x24
    NV_VIEWPORTF srcPartition;  // 0x28
    NV_VIEWPORTF viewportIn;  // 0x38
    _NV_SCALING scaling;  // 0x48
    NV_VIEWPORTF viewportOut;  // 0x4c
    _NV_TIMING_OVERRIDE timingOverride;  // 0x5c
    unsigned long refreshRate;  // 0x60
    unsigned long interlaced : 1;  // 0x64
    unsigned long hwModeSetOnly : 1;  // 0x64
    unsigned long SelectCustomTiming : 1;  // 0x64
    unsigned long needNullModeset : 1;  // 0x64
    unsigned long need6x4Modeset : 1;  // 0x64
    unsigned long forceModeSet : 1;  // 0x64
    unsigned long gpuId : 24;  // 0x64
    unsigned long isSliFocusDisplay : 1;  // 0x64
    unsigned long forceModeEnum : 1;  // 0x64
    _NV_DISPLAY_TV_FORMAT tvFormat;  // 0x68
    _NV_TIMING timing;  // 0x6c
};

struct NV_DISP_PATH_V2 {
    unsigned long version;  // 0x0
    unsigned long device;  // 0x4
    _NV_GPU_CONNECTOR_TYPE connector;  // 0x8
    unsigned long srcID;  // 0xc
    unsigned long srcImportance;  // 0x10
    unsigned long width;  // 0x14
    unsigned long height;  // 0x18
    unsigned long depth;  // 0x1c
    _NV_ROTATE rotation;  // 0x20
    _NV_FORMAT colorFormat;  // 0x24
    NV_VIEWPORTF srcPartition;  // 0x28
    NV_VIEWPORTF viewportIn;  // 0x38
    _NV_SCALING scaling;  // 0x48
    NV_VIEWPORTF viewportOut;  // 0x4c
    _NV_TIMING_OVERRIDE timingOverride;  // 0x5c
    unsigned long refreshRate;  // 0x60
    unsigned long interlaced : 1;  // 0x64
    unsigned long hwModeSetOnly : 1;  // 0x64
    unsigned long SelectCustomTiming : 1;  // 0x64
    unsigned long needNullModeset : 1;  // 0x64
    unsigned long need6x4Modeset : 1;  // 0x64
    unsigned long forceModeSet : 1;  // 0x64
    unsigned long gpuId : 24;  // 0x64
    unsigned long isSliFocusDisplay : 1;  // 0x64
    unsigned long forceModeEnum : 1;  // 0x64
    _NV_DISPLAY_TV_FORMAT tvFormat;  // 0x68
    _NV_TIMING timing;  // 0x6c
    unsigned long refreshRate1K;  // 0xcc
};

struct NV_VIEW_TARGET_INFO {
    char target[24];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long count;  // 0x4
};

struct NV_DISPLAY_PATH {
    unsigned long deviceMask;  // 0x0
    unsigned long sourceId;  // 0x4
    unsigned long bPrimary : 1;  // 0x8
    _NV_GPU_CONNECTOR_TYPE connector;  // 0xc
    unsigned long width;  // 0x10
    unsigned long height;  // 0x14
    unsigned long depth;  // 0x18
    _NV_FORMAT colorFormat;  // 0x1c
    _NV_ROTATE rotation;  // 0x20
    _NV_SCALING scaling;  // 0x24
    unsigned long refreshRate;  // 0x28
    unsigned long interlaced : 1;  // 0x2c
    _NV_DISPLAY_TV_FORMAT tvFormat;  // 0x30
    unsigned long posx;  // 0x34
    unsigned long posy;  // 0x38
    unsigned long bGDIPrimary : 1;  // 0x3c
    unsigned long bForceModeSet : 1;  // 0x3c
    unsigned long bFocusDisplay : 1;  // 0x3c
    unsigned long gpuId : 24;  // 0x3c
};

struct NV_DISPLAY_PATH_INFO_V3 {
    unsigned long version;  // 0x0
    unsigned long count;  // 0x4
    NV_DISPLAY_PATH path[2];  // 0x8
};

struct NV_DISPLAY_PATH_INFO {
    unsigned long version;  // 0x0
    unsigned long count;  // 0x4
    NV_DISPLAY_PATH path[4];  // 0x8
};

struct NV_UID {
    union {
        unsigned long data1;  // 0x0
        struct {
            unsigned char revMin;
            unsigned char revMaj;
            unsigned char verMin;
            unsigned char verMaj;
        } ver;
    };
    unsigned short data2;  // 0x4
    unsigned short data3;  // 0x6
    unsigned char data4[8];  // 0x8
};

struct NV_HDCP_CN {
    unsigned __int64 uSessionID : 37;  // 0x0
    unsigned __int64 uDisplay : 3;  // 0x0
    unsigned __int64 uReserved : 24;  // 0x0
};

struct NV_U40 {
    union {
        unsigned __int64 quadWord;  // 0x0
        struct {
            unsigned __int64 hugePart : 40;
            unsigned __int64 unusedPart : 24;
        } parts;
    };
};

struct NV_U56 {
    union {
        unsigned __int64 quadWord;  // 0x0
        struct {
            unsigned __int64 hugePart : 56;
            unsigned __int64 unusedPart : 8;
        } parts;
    };
};

struct NV_HDCP_BSTATUS {
    unsigned long ucDeviceCount : 7;  // 0x0
    unsigned long bMaxDevicesExceeded : 1;  // 0x0
    unsigned long bRepeaterDepth : 3;  // 0x0
    unsigned long bMaxCascadeExceeded : 1;  // 0x0
    unsigned long bHDMImode : 1;  // 0x0
    unsigned long bReserved : 19;  // 0x0
};

struct NV_HDCP_CS {
    unsigned __int64 uAttachPoints : 16;  // 0x0
    unsigned __int64 bNonHDCP : 1;  // 0x0
    unsigned __int64 uHeadIndex : 4;  // 0x0
    unsigned __int64 uRFUPlanes : 8;  // 0x0
    unsigned __int64 uNumberOfActiveHeads : 1;  // 0x0
    unsigned __int64 bHDCP22Encrypting : 1;  // 0x0
    unsigned __int64 uStreamIdType : 1;  // 0x0
    unsigned __int64 uReserved2 : 8;  // 0x0
    unsigned __int64 uAttachedPlanes : 8;  // 0x0
    unsigned __int64 bCloneMode : 1;  // 0x0
    unsigned __int64 bSpanMode : 1;  // 0x0
    unsigned __int64 reserved : 14;  // 0x0
};

struct NV_HDCP_STATUS {
    unsigned __int64 bEncrypting : 1;  // 0x0
    unsigned __int64 bRepeater : 1;  // 0x0
    unsigned __int64 bUserAccessible : 1;  // 0x0
    unsigned __int64 bExtUnprotected : 1;  // 0x0
    unsigned __int64 uPortIndex : 4;  // 0x0
    unsigned __int64 uNumPorts : 4;  // 0x0
    unsigned __int64 bInternalPanel : 1;  // 0x0
    unsigned __int64 bWideScope : 1;  // 0x0
    unsigned __int64 bHasCs : 1;  // 0x0
    unsigned __int64 bReadZ : 1;  // 0x0
    unsigned __int64 uReserved : 24;  // 0x0
    unsigned __int64 bDualLinkEven : 1;  // 0x0
    unsigned __int64 bDualLinkOdd : 1;  // 0x0
    unsigned __int64 bDualLinkCapable : 1;  // 0x0
    unsigned __int64 reserved : 21;  // 0x0
    unsigned long DisplayId;  // 0x8
};

struct NV_HDCP_BCAPS {
    unsigned long BCaps : 15;  // 0x0
    unsigned long HDCPMode : 1;  // 0x0
    unsigned long HDCPVersion : 8;  // 0x0
    unsigned long bReserved : 8;  // 0x0
};

enum NV_HDCP_FLAGS {
    NV_HDCP_FLAGS_NULL,
    NV_HDCP_FLAGS_APINDEX,
    NV_HDCP_FLAGS_AN = 16,
    NV_HDCP_FLAGS_AKSV = 32,
    NV_HDCP_FLAGS_BKSV = 64,
    NV_HDCP_FLAGS_BSTATUS = 128,
    NV_HDCP_FLAGS_CN = 256,
    NV_HDCP_FLAGS_CKSV = 512,
    NV_HDCP_FLAGS_DKSV = 0x400,
    NV_HDCP_FLAGS_KP = 0x1000,
    NV_HDCP_FLAGS_S = 0x2000,
    NV_HDCP_FLAGS_CS = 0x4000,
    NV_HDCP_FLAGS_V = 0x10000,
    NV_HDCP_FLAGS_MP = 0x20000,
    NV_HDCP_FLAGS_BKSVLIST = 0x40000,
    NV_HDCP_FLAGS_DUAL_LINK = 0x100000,
    NV_HDCP_FLAGS_ALWAYS_AUTH = 0x200000,
    NV_HDCP_FLAGS_ON_BY_DEMAND = 0,
    NV_HDCP_FLAGS_ABORT_UNTRUST = 0x400000,
    NV_HDCP_FLAGS_ABORT_UNRELBL = 0x800000,
    NV_HDCP_FLAGS_ABORT_KSV_LEN = 0x1000000,
    NV_HDCP_FLAGS_ABORT_KSV_SIG = 0x2000000,
    NV_HDCP_FLAGS_ABORT_SRM_SIG = 0x4000000,
    NV_HDCP_FLAGS_ABORT_SRM_REV = 0x8000000,
    NV_HDCP_FLAGS_ABORT_NORDY = 0x10000000,
    NV_HDCP_FLAGS_ABORT_KSVTOP = 0x20000000,
    NV_HDCP_FLAGS_ABORT_BADBKSV = 0x40000000,
};

enum NV_HDCP_COMMANDS {
    NV_HDCP_CMD_NULL,
    NV_HDCP_CMD_QUERY_HEAD_CONFIG,
    NV_HDCP_CMD_READ_LINK_STATUS,
    NV_HDCP_CMD_VALIDATE_LINK,
    NV_HDCP_CMD_RENEGOTIATE,
    NV_HDCP_CMD_ABORTAUTHENTICATION,
    NV_HDCP_CMD_SETLINKPOLICY,
};

enum NV_HDCP_RET_STATUS {
    NV_HDCP_STATUS_SUCCESS,
    NV_HDCP_STATUS_UNSUCCESSFUL = -1073741823,
    NV_HDCP_STATUS_PENDING = 259,
    NV_HDCP_STATUS_LINK_FAILED = -1073741506,
    NV_HDCP_STATUS_INVALID_PARAMETER = -1073741811,
    NV_HDCP_STATUS_INVALID_PARAMETER_MIX = -1073741776,
    NV_HDCP_STATUS_NO_MEMORY = -1073741801,
    NV_HDCP_STATUS_BAD_TOKEN_TYPE = -1073741656,
};

struct _NV_HDCP_PACKET_V1 {
    NV_UID uidHDCP;  // 0x0
    unsigned long packetSize;  // 0x10
    unsigned long hDisplayContext;  // 0x14
    NV_HDCP_COMMANDS cmdCommand;  // 0x18
    NV_HDCP_FLAGS flFlags;  // 0x1c
    NV_HDCP_RET_STATUS hdcpPacketStatus;  // 0x20
    unsigned long apIndex;  // 0x24
    NV_HDCP_CN cN;  // 0x28
    NV_U40 cKsv;  // 0x30
    NV_HDCP_BSTATUS bStatus[16];  // 0x38
    NV_HDCP_STATUS hdcpStatus[16];  // 0x78
    NV_HDCP_CS cS;  // 0x138
    NV_U56 kP[2];  // 0x140
    NV_U40 aN[2];  // 0x150
    NV_U40 aKsv[2];  // 0x160
    NV_U40 dKsv[2];  // 0x170
    unsigned char vP[20];  // 0x180
    unsigned __int64 mP;  // 0x194
    unsigned long numBKSVs;  // 0x19c
    NV_U40 bKsvList[127];  // 0x1a0
};

struct _NV_HDCP_PACKET {
    NV_UID uidHDCP;  // 0x0
    unsigned long packetSize;  // 0x10
    unsigned long hDisplayContext;  // 0x14
    NV_HDCP_COMMANDS cmdCommand;  // 0x18
    NV_HDCP_FLAGS flFlags;  // 0x1c
    NV_HDCP_RET_STATUS hdcpPacketStatus;  // 0x20
    unsigned long apIndex;  // 0x24
    NV_HDCP_CN cN;  // 0x28
    NV_U40 cKsv;  // 0x30
    NV_HDCP_BSTATUS bStatus[16];  // 0x38
    NV_HDCP_STATUS hdcpStatus[16];  // 0x78
    NV_HDCP_CS cS;  // 0x138
    NV_U56 kP[2];  // 0x140
    NV_U40 aN[2];  // 0x150
    NV_U40 aKsv[2];  // 0x160
    NV_U40 dKsv[2];  // 0x170
    unsigned char vP[20];  // 0x180
    unsigned __int64 mP;  // 0x194
    unsigned long numBKSVs;  // 0x19c
    NV_U40 bKsvList[127];  // 0x1a0
    NV_HDCP_BCAPS hdcpBCaps[16];  // 0x598
};

struct _NV_HDCP_INFO_V1 {
    unsigned long version;  // 0x0
    _NV_HDCP_PACKET_V1 nvHdcpPacket;  // 0x4
};

struct _NV_HDCP_INFO_V2 {
    unsigned long version;  // 0x0
    _NV_HDCP_PACKET nvHdcpPacket;  // 0x4
};

struct NV_3D_APP_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned long processId;  // 0x4
    char processName[64];  // 0x8
};

struct NV_3D_APP_INFO_V2 {
    unsigned long version;  // 0x0
    unsigned long processId;  // 0x4
    char processName[256];  // 0x8
};

struct _NV_POSITION {
    int x;  // 0x0
    int y;  // 0x4
};

struct _NV_RESOLUTION {
    unsigned long width;  // 0x0
    unsigned long height;  // 0x4
    unsigned long colorDepth;  // 0x8
};

struct _NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO_V1 {
    unsigned long version;  // 0x0
    _NV_ROTATE rotation;  // 0x4
    _NV_SCALING scaling;  // 0x8
    unsigned long refreshRate1K;  // 0xc
    unsigned long interlaced : 1;  // 0x10
    unsigned long primary : 1;  // 0x10
    unsigned long reservedBit1 : 1;  // 0x10
    unsigned long disableVirtualModeSupport : 1;  // 0x10
    unsigned long isPreferredUnscaledTarget : 1;  // 0x10
    unsigned long reserved : 27;  // 0x10
    _NV_GPU_CONNECTOR_TYPE connector;  // 0x14
    _NV_DISPLAY_TV_FORMAT tvFormat;  // 0x18
    _NV_TIMING_OVERRIDE timingOverride;  // 0x1c
    _NV_TIMING timing;  // 0x20
};

struct _NV_DISPLAYCONFIG_PATH_TARGET_INFO_V1 {
    unsigned long displayId;  // 0x0
    _NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO_V1 * details;  // 0x8
};

struct _NV_DISPLAYCONFIG_PATH_TARGET_INFO_V2 {
    unsigned long displayId;  // 0x0
    _NV_DISPLAYCONFIG_PATH_ADVANCED_TARGET_INFO_V1 * details;  // 0x8
    unsigned long targetId;  // 0x10
};

enum _NV_DISPLAYCONFIG_SPANNING_ORIENTATION {
    NV_DISPLAYCONFIG_SPAN_NONE,
    NV_DISPLAYCONFIG_SPAN_HORIZONTAL,
    NV_DISPLAYCONFIG_SPAN_VERTICAL,
};

struct _NV_DISPLAYCONFIG_SOURCE_MODE_INFO_V1 {
    _NV_RESOLUTION resolution;  // 0x0
    _NV_FORMAT colorFormat;  // 0xc
    _NV_POSITION position;  // 0x10
    _NV_DISPLAYCONFIG_SPANNING_ORIENTATION spanningOrientation;  // 0x18
    unsigned long bGDIPrimary : 1;  // 0x1c
    unsigned long bSLIFocus : 1;  // 0x1c
    unsigned long reserved : 30;  // 0x1c
};

struct _NV_DISPLAYCONFIG_PATH_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned long reserved_sourceId;  // 0x4
    unsigned long targetInfoCount;  // 0x8
    _NV_DISPLAYCONFIG_PATH_TARGET_INFO_V1 * targetInfo;  // 0x10
    _NV_DISPLAYCONFIG_SOURCE_MODE_INFO_V1 * sourceModeInfo;  // 0x18
};

struct _NV_DISPLAYCONFIG_PATH_INFO {
    unsigned long version;  // 0x0
    union {
        unsigned long sourceId;  // 0x4
        unsigned long reserved_sourceId;  // 0x4
    };
    unsigned long targetInfoCount;  // 0x8
    _NV_DISPLAYCONFIG_PATH_TARGET_INFO_V2 * targetInfo;  // 0x10
    _NV_DISPLAYCONFIG_SOURCE_MODE_INFO_V1 * sourceModeInfo;  // 0x18
    unsigned long IsNonNVIDIAAdapter : 1;  // 0x20
    unsigned long reserved : 31;  // 0x20
    void * pOSAdapterID;  // 0x28
};

enum _NV_DISPLAYCONFIG_FLAGS {
    NV_DISPLAYCONFIG_VALIDATE_ONLY = 1,
    NV_DISPLAYCONFIG_SAVE_TO_PERSISTENCE,
    NV_DISPLAYCONFIG_DRIVER_RELOAD_ALLOWED = 4,
    NV_DISPLAYCONFIG_FORCE_MODE_ENUMERATION = 8,
};

struct NV_DISPLAY_DRIVER_VERSION {
    unsigned long version;  // 0x0
    unsigned long drvVersion;  // 0x4
    unsigned long bldChangeListNum;  // 0x8
    char szBuildBranchString[64];  // 0xc
    char szAdapterString[64];  // 0x4c
};

struct NV_DISPLAY_DRIVER_MEMORY_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned long dedicatedVideoMemory;  // 0x4
    unsigned long availableDedicatedVideoMemory;  // 0x8
    unsigned long systemVideoMemory;  // 0xc
    unsigned long sharedSystemMemory;  // 0x10
};

struct NV_DISPLAY_DRIVER_MEMORY_INFO_V2 {
    unsigned long version;  // 0x0
    unsigned long dedicatedVideoMemory;  // 0x4
    unsigned long availableDedicatedVideoMemory;  // 0x8
    unsigned long systemVideoMemory;  // 0xc
    unsigned long sharedSystemMemory;  // 0x10
    unsigned long curAvailableDedicatedVideoMemory;  // 0x14
};

struct NV_DRIVER_MEMORY_INFO {
    unsigned long version;  // 0x0
    unsigned long dedicatedVideoMemory;  // 0x4
    unsigned long systemVideoMemory;  // 0x8
    unsigned long sharedSystemMemory;  // 0xc
};

enum NV_3D_PROPERTY {
    NV_3D_PROPERTY_AS = 1,
    NV_3D_PROPERTY_AA,
    NV_3D_PROPERTY_AF,
    NV_3D_PROPERTY_MAX_FRAMES,
    NV_3D_PROPERTY_TEX_FILTER,
};

struct NV_3D_SETTING {
    unsigned long version;  // 0x0
    NV_3D_PROPERTY settingName;  // 0x4
    unsigned long flags;  // 0x8
    unsigned long defaultValue;  // 0xc
    unsigned long currentValue;  // 0x10
};

struct NV_3D_SETTING_RANGE {
    unsigned long version;  // 0x0
    NV_3D_PROPERTY settingName;  // 0x4
    unsigned long value[25];  // 0x8
    unsigned long validRangeCount;  // 0x6c
};

enum NV_MONITOR_CONN_TYPE {
    NV_MONITOR_CONN_TYPE_UNINITIALIZED,
    NV_MONITOR_CONN_TYPE_VGA,
    NV_MONITOR_CONN_TYPE_COMPONENT,
    NV_MONITOR_CONN_TYPE_SVIDEO,
    NV_MONITOR_CONN_TYPE_HDMI,
    NV_MONITOR_CONN_TYPE_DVI,
    NV_MONITOR_CONN_TYPE_LVDS,
    NV_MONITOR_CONN_TYPE_DP,
    NV_MONITOR_CONN_TYPE_COMPOSITE,
    NV_MONITOR_CONN_TYPE_UNKNOWN = -1,
};

struct _NV_GPU_DISPLAYIDS {
    unsigned long version;  // 0x0
    NV_MONITOR_CONN_TYPE connectorType;  // 0x4
    unsigned long displayId;  // 0x8
    unsigned long isDynamic : 1;  // 0xc
    unsigned long isMultiStreamRootNode : 1;  // 0xc
    unsigned long isActive : 1;  // 0xc
    unsigned long isCluster : 1;  // 0xc
    unsigned long isOSVisible : 1;  // 0xc
    unsigned long isWFD : 1;  // 0xc
    unsigned long isConnected : 1;  // 0xc
    unsigned long padding : 3;  // 0xc
    unsigned long isVRDisplay : 1;  // 0xc
    unsigned long isDirectMode : 1;  // 0xc
    unsigned long reservedInternal : 5;  // 0xc
    unsigned long isPhysicallyConnected : 1;  // 0xc
    unsigned long reserved : 14;  // 0xc
};

enum NV_SYSTEM_TYPE {
    NV_SYSTEM_TYPE_UNKNOWN,
    NV_SYSTEM_TYPE_LAPTOP,
    NV_SYSTEM_TYPE_DESKTOP,
};

enum _NV_GPU_OUTPUT_TYPE {
    NVAPI_GPU_OUTPUT_UNKNOWN,
    NVAPI_GPU_OUTPUT_CRT,
    NVAPI_GPU_OUTPUT_DFP,
    NVAPI_GPU_OUTPUT_TV,
};

struct NV_GPU_DISPLAY_MODE {
    unsigned long version;  // 0x0
    unsigned long activeWidth;  // 0x4
    unsigned long activeHeight;  // 0x8
    unsigned long totalWidth;  // 0xc
    unsigned long totalHeight;  // 0x10
    unsigned long depth;  // 0x14
    unsigned long frequency;  // 0x18
};

enum _NV_GPU_FLATPANEL_SIGNAL_TYPE {
    NV_GPU_FLATPANEL_SIGNAL_TYPE_TMDS,
    NV_GPU_FLATPANEL_SIGNAL_TYPE_LVDS,
    NV_GPU_FLATPANEL_SIGNAL_TYPE_SDI,
    NV_GPU_FLATPANEL_SIGNAL_TYPE_DISPLAYPORT,
};

enum _NV_GPU_FLATPANEL_SIGNAL_LINK {
    NV_GPU_FLATPANEL_SIGNAL_SINGLE_LINK = 1,
    NV_GPU_FLATPANEL_SIGNAL_DUAL_LINK,
};

enum _NV_GPU_FLATPANEL_SIGNAL_DISPLAYPORT_LANES {
    NV_GPU_FLATPANEL_SIGNAL_DISPLAYPORT_NONE,
    NV_GPU_FLATPANEL_SIGNAL_DISPLAYPORT_SINGLE_LANE,
    NV_GPU_FLATPANEL_SIGNAL_DISPLAYPORT_DUAL_LANE,
    NV_GPU_FLATPANEL_SIGNAL_DISPLAYPORT_QUAD_LANE,
};

enum _NV_GPU_FLATPANEL_SIGNAL_COLOR_FLAGS {
    NV_GPU_FLATPANEL_SIGNAL_COLOR_LIMITED_RANGE = 1,
    NV_GPU_FLATPANEL_SIGNAL_COLOR_AUTO_CONFIGURE,
    NV_GPU_FLATPANEL_SIGNAL_COLOR_FORMAT_YCBCR422_CAPABLE = 4,
    NV_GPU_FLATPANEL_SIGNAL_COLOR_FORMAT_YCBCR444_CAPABLE = 8,
};

struct NV_GPU_FLAT_PANEL_INFO {
    unsigned long version;  // 0x0
    _NV_GPU_FLATPANEL_SIGNAL_TYPE signalType;  // 0x4
    _NV_GPU_FLATPANEL_SIGNAL_LINK linkType;  // 0x8
    _NV_GPU_FLATPANEL_SIGNAL_DISPLAYPORT_LANES displayPortLanes;  // 0xc
    unsigned long colorFlags;  // 0x10
    unsigned long hdmiCapable : 1;  // 0x14
    unsigned long scalerDisabled : 1;  // 0x14
    unsigned long refreshRateLocked : 1;  // 0x14
};

enum _NV_GPU_TYPE {
    NV_SYSTEM_TYPE_GPU_UNKNOWN,
    NV_SYSTEM_TYPE_IGPU,
    NV_SYSTEM_TYPE_DGPU,
};

enum _NV_GPU_BUS_TYPE {
    NVAPI_GPU_BUS_TYPE_UNDEFINED,
    NVAPI_GPU_BUS_TYPE_PCI,
    NVAPI_GPU_BUS_TYPE_AGP,
    NVAPI_GPU_BUS_TYPE_PCI_EXPRESS,
    NVAPI_GPU_BUS_TYPE_FPCI,
    NVAPI_GPU_BUS_TYPE_AXI,
};

struct _NV_BOARD_INFO {
    unsigned long version;  // 0x0
    unsigned char BoardNum[16];  // 0x4
};

enum NV_GPU_RAM_TYPE {
    NV_GPU_RAM_TYPE_UNKNOWN,
    NV_GPU_RAM_TYPE_SDRAM,
    NV_GPU_RAM_TYPE_DDR1,
    NV_GPU_RAM_TYPE_DDR2,
    NV_GPU_RAM_TYPE_GDDR2,
    NV_GPU_RAM_TYPE_GDDR3,
    NV_GPU_RAM_TYPE_GDDR4,
    NV_GPU_RAM_TYPE_DDR3,
    NV_GPU_RAM_TYPE_GDDR5,
    NV_GPU_RAM_TYPE_LPDDR2,
};

enum NV_GPU_RAM_VENDOR_ID {
    NV_GPU_RAM_VENDOR_ID_UNKNOWN,
    NV_GPU_RAM_VENDOR_ID_SAMSUNG,
    NV_GPU_RAM_VENDOR_ID_QIMONDA,
    NV_GPU_RAM_VENDOR_ID_ELPIDA,
    NV_GPU_RAM_VENDOR_ID_ETRON,
    NV_GPU_RAM_VENDOR_ID_NANYA,
    NV_GPU_RAM_VENDOR_ID_HYNIX,
    NV_GPU_RAM_VENDOR_ID_MOSEL,
    NV_GPU_RAM_VENDOR_ID_WINBOND,
    NV_GPU_RAM_VENDOR_ID_ESMT,
    NV_GPU_RAM_VENDOR_ID_MICRON,
};

enum _NV_GPU_FB_LOCATION {
    NV_GPU_FB_RAM_LOCATION_UNKNOWN,
    NV_GPU_FB_RAM_LOCATION_GPU_DEDICATED,
    NV_GPU_FB_RAM_LOCATION_SYS_SHARED,
    NV_GPU_FB_RAM_LOCATION_SYS_DEDICATED,
};

enum _NV_GPU_CLOCK_INFO_DOMAIN_ID {
    NVAPI_GPU_CLOCK_INFO_DOMAIN_NV,
    NVAPI_GPU_CLOCK_INFO_DOMAIN_M = 4,
    NVAPI_GPU_CLOCK_INFO_DOMAIN_HOTCLK = 7,
    NVAPI_GPU_CLOCK_INFO_DOMAIN_UNDEFINED = 32,
};

enum _NV_GPU_PERF_CLOCK_DOMAIN_ID {
    NVAPI_GPU_PERF_CLOCK_DOMAIN_GRAPHICS_CLK,
    NVAPI_GPU_PERF_CLOCK_DOMAIN_MEMORY_CLK = 4,
    NVAPI_GPU_PERF_CLOCK_DOMAIN_PROCESSOR_CLK = 7,
};

enum _NV_GPU_PUBLIC_CLOCK_ID {
    NVAPI_GPU_PUBLIC_CLOCK_GRAPHICS,
    NVAPI_GPU_PUBLIC_CLOCK_MEMORY = 4,
    NVAPI_GPU_PUBLIC_CLOCK_PROCESSOR = 7,
    NVAPI_GPU_PUBLIC_CLOCK_VIDEO,
    NVAPI_GPU_PUBLIC_CLOCK_UNDEFINED = 32,
};

enum _NV_GPU_PERF_VOLTAGE_INFO_DOMAIN_ID {
    NVAPI_GPU_PERF_VOLTAGE_INFO_DOMAIN_CORE,
    NVAPI_GPU_PERF_VOLTAGE_INFO_DOMAIN_UNDEFINED = 16,
};

struct NV_GPU_CLOCK_FREQUENCIES_V1 {
    char domain[256];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long reserved;  // 0x4
};

enum NV_GPU_CLOCK_FREQUENCIES_CLOCK_TYPE {
    NV_GPU_CLOCK_FREQUENCIES_CURRENT_FREQ,
    NV_GPU_CLOCK_FREQUENCIES_BASE_CLOCK,
    NV_GPU_CLOCK_FREQUENCIES_BOOST_CLOCK,
    NV_GPU_CLOCK_FREQUENCIES_CLOCK_TYPE_NUM,
};

struct NV_GPU_CLOCK_FREQUENCIES_V2 {
    char domain[256];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long ClockType : 2;  // 0x4
    unsigned long reserved : 22;  // 0x4
    unsigned long reserved1 : 8;  // 0x4
};

struct NV_GPU_PERF_CLOCK_TABLE {
    char perfLevel[10848];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long levelCount;  // 0x4
    unsigned long gpuPerflevel;  // 0x8
    unsigned long domainCount;  // 0xc
    unsigned long gpuPerfFlags;  // 0x10
};

enum NV_COOLER_TYPE {
    NVAPI_COOLER_TYPE_NONE,
    NVAPI_COOLER_TYPE_FAN,
    NVAPI_COOLER_TYPE_WATER,
    NVAPI_COOLER_TYPE_LIQUID_NO2,
};

enum NV_COOLER_CONTROLLER {
    NVAPI_COOLER_CONTROLLER_NONE,
    NVAPI_COOLER_CONTROLLER_ADI,
    NVAPI_COOLER_CONTROLLER_INTERNAL,
};

enum NV_COOLER_POLICY {
    NVAPI_COOLER_POLICY_NONE,
    NVAPI_COOLER_POLICY_MANUAL,
    NVAPI_COOLER_POLICY_PERF,
    NVAPI_COOLER_POLICY_TEMPERATURE_DISCRETE = 4,
    NVAPI_COOLER_POLICY_TEMPERATURE_CONTINUOUS = 8,
    NVAPI_COOLER_POLICY_TEMPERATURE_CONTINUOUS_SW = 16,
    NVAPI_COOLER_POLICY_DEFAULT = 32,
};

enum NV_COOLER_TARGET {
    NVAPI_COOLER_TARGET_NONE,
    NVAPI_COOLER_TARGET_GPU,
    NVAPI_COOLER_TARGET_MEMORY,
    NVAPI_COOLER_TARGET_POWER_SUPPLY = 4,
    NVAPI_COOLER_TARGET_ALL = 7,
    NVAPI_COOLER_TARGET_VCD_COOLER1,
    NVAPI_COOLER_TARGET_VCD_COOLER2,
    NVAPI_COOLER_TARGET_VCD_COOLER3,
    NVAPI_COOLER_TARGET_VCD_COOLER4,
    NVAPI_COOLER_TARGET_VCD_COOLER5,
    NVAPI_COOLER_TARGET_VCD_COOLER6,
    NVAPI_COOLER_TARGET_VCD_COOLER7,
    NVAPI_COOLER_TARGET_VCD_COOLER8,
    NVAPI_COOLER_TARGET_VCD_COOLER9,
    NVAPI_COOLER_TARGET_VCD_COOLER10,
    NVAPI_COOLER_TARGET_VCD_COOLER11,
    NVAPI_COOLER_TARGET_VCD_COOLER12,
    NVAPI_COOLER_TARGET_VCD_COOLER13,
    NVAPI_COOLER_TARGET_VCD_COOLER14,
    NVAPI_COOLER_TARGET_VCD_COOLER15,
    NVAPI_COOLER_TARGET_VCD_COOLER16,
    NVAPI_COOLER_TARGET_VCD_COOLER17,
    NVAPI_COOLER_TARGET_VCD_COOLER18,
    NVAPI_COOLER_TARGET_VCD_COOLER19,
    NVAPI_COOLER_TARGET_VCD_COOLER20,
};

enum NV_COOLER_CONTROL {
    NVAPI_COOLER_CONTROL_NONE,
    NVAPI_COOLER_CONTROL_TOGGLE,
    NVAPI_COOLER_CONTROL_VARIABLE,
};

enum NV_COOLER_ACTIVITY_LEVEL {
    NVAPI_INACTIVE,
    NVAPI_ACTIVE,
};

struct NV_COOLER_TACHOMETER {
    unsigned long speedRPM;  // 0x0
    unsigned char bSupported;  // 0x4
    unsigned long maxSpeedRPM;  // 0x8
    unsigned long minSpeedRPM;  // 0xc
};

struct NV_GPU_GETCOOLER_SETTINGS_V1 {
    char cooler[144];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long count;  // 0x4
};

struct NV_GPU_GETCOOLER_SETTINGS_V2 {
    char cooler[960];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long count;  // 0x4
};

struct NV_GPU_GETCOOLER_SETTINGS_V3 {
    char cooler[1280];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long count;  // 0x4
};

struct NV_GPU_GETCOOLER_SETTINGS_V4 {
    char cooler[1360];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long count;  // 0x4
};

struct NV_GPU_SETCOOLER_LEVEL_V1 {
    char cooler[24];  // an unnamed type
    unsigned long version;  // 0x0
};

struct NV_GPU_SETCOOLER_LEVEL_V2 {
    char cooler[160];  // an unnamed type
    unsigned long version;  // 0x0
};

struct NV_GPU_COOLER_POLICY_TABLE {
    char policyCoolerLevel[288];  // an unnamed type
    unsigned long version;  // 0x0
    NV_COOLER_POLICY policy;  // 0x4
};

enum _NV_GPU_PERF_PSTATE_ID {
    NVAPI_GPU_PERF_PSTATE_P0,
    NVAPI_GPU_PERF_PSTATE_P1,
    NVAPI_GPU_PERF_PSTATE_P2,
    NVAPI_GPU_PERF_PSTATE_P3,
    NVAPI_GPU_PERF_PSTATE_P4,
    NVAPI_GPU_PERF_PSTATE_P5,
    NVAPI_GPU_PERF_PSTATE_P6,
    NVAPI_GPU_PERF_PSTATE_P7,
    NVAPI_GPU_PERF_PSTATE_P8,
    NVAPI_GPU_PERF_PSTATE_P9,
    NVAPI_GPU_PERF_PSTATE_P10,
    NVAPI_GPU_PERF_PSTATE_P11,
    NVAPI_GPU_PERF_PSTATE_P12,
    NVAPI_GPU_PERF_PSTATE_P13,
    NVAPI_GPU_PERF_PSTATE_P14,
    NVAPI_GPU_PERF_PSTATE_P15,
    NVAPI_GPU_PERF_PSTATE_UNDEFINED,
    NVAPI_GPU_PERF_PSTATE_ALL,
};

struct NV_GPU_PERF_PSTATES_INFO_V1 {
    char pstates[6272];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long flags;  // 0x4
    unsigned long numPstates;  // 0x8
    unsigned long numClocks;  // 0xc
};

struct NV_GPU_PERF_PSTATES_INFO_V2 {
    char pstates[9344];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long flags;  // 0x4
    unsigned long numPstates;  // 0x8
    unsigned long numClocks;  // 0xc
    unsigned long numVoltages;  // 0x10
};

enum NV_GPU_PERF_PSTATE20_CLOCK_TYPE_ID {
    NVAPI_GPU_PERF_PSTATE20_CLOCK_TYPE_SINGLE,
    NVAPI_GPU_PERF_PSTATE20_CLOCK_TYPE_RANGE,
};

struct NV_GPU_PERF_PSTATES20_PARAM_DELTA {
    int value;  // 0x0
    struct {
        int min;
        int max;
    } valueRange;
};

struct NV_GPU_PSTATE20_CLOCK_ENTRY_V1 {
    _NV_GPU_PUBLIC_CLOCK_ID domainId;  // 0x0
    NV_GPU_PERF_PSTATE20_CLOCK_TYPE_ID typeId;  // 0x4
    unsigned long bIsEditable : 1;  // 0x8
    unsigned long reserved : 31;  // 0x8
    NV_GPU_PERF_PSTATES20_PARAM_DELTA freqDelta_kHz;  // 0xc
    union {
        struct {
            unsigned long freq_kHz;
        } single;
        struct {
            unsigned long minFreq_kHz;
            unsigned long maxFreq_kHz;
            _NV_GPU_PERF_VOLTAGE_INFO_DOMAIN_ID domainId;
            unsigned long minVoltage_uV;
            unsigned long maxVoltage_uV;
        } range;
    } data;
};

struct NV_GPU_PSTATE20_BASE_VOLTAGE_ENTRY_V1 {
    _NV_GPU_PERF_VOLTAGE_INFO_DOMAIN_ID domainId;  // 0x0
    unsigned long bIsEditable : 1;  // 0x4
    unsigned long reserved : 31;  // 0x4
    unsigned long volt_uV;  // 0x8
    NV_GPU_PERF_PSTATES20_PARAM_DELTA voltDelta_uV;  // 0xc
};

struct NV_GPU_PERF_PSTATES20_INFO_V1 {
    char pstates[7296];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long bIsEditable : 1;  // 0x4
    unsigned long reserved : 31;  // 0x4
    unsigned long numPstates;  // 0x8
    unsigned long numClocks;  // 0xc
    unsigned long numBaseVoltages;  // 0x10
};

struct _NV_GPU_PERF_PSTATES20_INFO_V2 {
    char pstates[7296];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long bIsEditable : 1;  // 0x4
    unsigned long reserved : 31;  // 0x4
    unsigned long numPstates;  // 0x8
    unsigned long numClocks;  // 0xc
    unsigned long numBaseVoltages;  // 0x10
    struct {
        unsigned long numVoltages;
        NV_GPU_PSTATE20_BASE_VOLTAGE_ENTRY_V1 voltages[4];
    } ov;
};

enum _NV_PERF_PSTATE_CLIENT_LIMIT_ID {
    NVAPI_PERF_PSTATE_CLIENT_LIMIT_HARD = 1,
    NVAPI_PERF_PSTATE_CLIENT_LIMIT_SOFT,
    NVAPI_PERF_PSTATE_CLIENT_LIMIT_BOTH,
};

enum NV_GPU_PERF_POLICY_ID_SW {
    NV_GPU_PERF_POLICY_ID_SW_POWER,
    NV_GPU_PERF_POLICY_ID_SW_THERMAL,
    NV_GPU_PERF_POLICY_ID_SW_RELIABILITY,
    NV_GPU_PERF_POLICY_ID_SW_OPERATING,
    NV_GPU_PERF_POLICY_ID_SW_UTILIZATION,
    NV_GPU_PERF_POLICY_ID_SW_SLI_GPU_BOOST_SYNC,
};

enum NV_GPU_PERF_POINT_ID {
    NV_GPU_PERF_POINT_ID_MAX_CLOCK,
    NV_GPU_PERF_POINT_ID_BOOST_CLOCK,
    NV_GPU_PERF_POINT_ID_BASE_CLOCK,
};

struct NV_GPU_PERF_POLICIES_INFO_PARAMS_V1 {
    unsigned long version;  // 0x0
    unsigned long supportedPointMask;  // 0x4
    unsigned long supportedPolicyMask;  // 0x8
    unsigned long rsvd[16];  // 0xc
};

struct NV_GPU_PERF_POLICY_STATUS_V1 {
    unsigned long perfPointMask;  // 0x0
    unsigned __int64 perfPointTimeNs[6];  // 0x8
    unsigned long rsvd[8];  // 0x38
};

struct NV_GPU_PERF_POLICIES_STATUS_PARAMS_V1 {
    unsigned long version;  // 0x0
    unsigned long requestedPolicyMask;  // 0x4
    unsigned __int64 referenceTimeNs;  // 0x8
    unsigned long limitingPoliciesMask;  // 0x10
    NV_GPU_PERF_POLICY_STATUS_V1 global;  // 0x18
    NV_GPU_PERF_POLICY_STATUS_V1 policies[12];  // 0x70
    unsigned long rsvd[48];  // 0x490
};

enum _NV_GPU_UTILIZATION_DOMAIN_ID {
    NVAPI_GPU_UTILIZATION_DOMAIN_GPU,
    NVAPI_GPU_UTILIZATION_DOMAIN_FB,
    NVAPI_GPU_UTILIZATION_DOMAIN_VID,
    NVAPI_GPU_UTILIZATION_DOMAIN_BUS,
};

struct NV_GPU_DYNAMIC_PSTATES_INFO_EX {
    char utilization[64];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long flags;  // 0x4
};

struct NV_GPU_PERF_VOLTAGES {
    char domains[16576];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long flags;  // 0x4
    unsigned long numDomains;  // 0x8
};

enum NV_THERMAL_TARGET {
    NVAPI_THERMAL_TARGET_NONE,
    NVAPI_THERMAL_TARGET_GPU,
    NVAPI_THERMAL_TARGET_MEMORY,
    NVAPI_THERMAL_TARGET_POWER_SUPPLY = 4,
    NVAPI_THERMAL_TARGET_BOARD = 8,
    NVAPI_THERMAL_TARGET_VCD_BOARD,
    NVAPI_THERMAL_TARGET_VCD_INLET,
    NVAPI_THERMAL_TARGET_VCD_OUTLET,
    NVAPI_THERMAL_TARGET_ALL = 15,
    NVAPI_THERMAL_TARGET_UNKNOWN = -1,
};

enum NV_THERMAL_CONTROLLER {
    NVAPI_THERMAL_CONTROLLER_NONE,
    NVAPI_THERMAL_CONTROLLER_GPU_INTERNAL,
    NVAPI_THERMAL_CONTROLLER_ADM1032,
    NVAPI_THERMAL_CONTROLLER_MAX6649,
    NVAPI_THERMAL_CONTROLLER_MAX1617,
    NVAPI_THERMAL_CONTROLLER_LM99,
    NVAPI_THERMAL_CONTROLLER_LM89,
    NVAPI_THERMAL_CONTROLLER_LM64,
    NVAPI_THERMAL_CONTROLLER_ADT7473,
    NVAPI_THERMAL_CONTROLLER_SBMAX6649,
    NVAPI_THERMAL_CONTROLLER_VBIOSEVT,
    NVAPI_THERMAL_CONTROLLER_OS,
    NVAPI_THERMAL_CONTROLLER_UNKNOWN = -1,
};

struct NV_GPU_THERMAL_SETTINGS_V1 {
    char sensor[60];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long count;  // 0x4
};

struct NV_GPU_THERMAL_SETTINGS_V2 {
    char sensor[60];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long count;  // 0x4
};

enum NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_ID {
    NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_GPS,
    NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_ACOUSTIC,
};

enum NV_GPU_CLIENT_THERMAL_READING_ID {
    NV_GPU_CLIENT_THERMAL_READING_ID_GPU_AVG,
    NV_GPU_CLIENT_THERMAL_READING_ID_GPU_MAX,
    NV_GPU_CLIENT_THERMAL_READING_ID_BOARD,
    NV_GPU_CLIENT_THERMAL_READING_ID_MEMORY,
    NV_GPU_CLIENT_THERMAL_READING_ID_PWR_SUPPLY,
};

struct NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_INFO_V1 {
    NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_ID policyId;  // 0x0
    NV_GPU_CLIENT_THERMAL_READING_ID channelId;  // 0x4
    int thermalLimitMin;  // 0x8
    int thermalLimitDefault;  // 0xc
    int thermalLimitMax;  // 0x10
};

struct NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_INFO_V2 {
    NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_ID policyId;  // 0x0
    NV_GPU_CLIENT_THERMAL_READING_ID channelId;  // 0x4
    int thermalLimitMin;  // 0x8
    int thermalLimitDefault;  // 0xc
    int thermalLimitMax;  // 0x10
    unsigned char acousticPreferenceAvailable : 1;  // 0x14
    unsigned char reserved : 7;  // 0x14
};

struct NV_GPU_CLIENT_THERMAL_POLICIES_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned char isSupported : 1;  // 0x4
    unsigned char reserved : 7;  // 0x4
    unsigned char numPolicies;  // 0x5
    NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_INFO_V1 policies[4];  // 0x8
};

struct _NV_GPU_CLIENT_THERMAL_POLICIES_INFO_V2 {
    unsigned long version;  // 0x0
    unsigned char isSupported : 1;  // 0x4
    unsigned char reserved : 7;  // 0x4
    unsigned char numPolicies;  // 0x5
    NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_INFO_V2 policies[4];  // 0x8
};

struct NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_STATUS_V1 {
    NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_ID policyId;  // 0x0
    int thermalLimit;  // 0x4
};

struct _NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_STATUS_V2 {
    NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_ID policyId;  // 0x0
    int thermalLimit;  // 0x4
    unsigned char preferAcoustics : 1;  // 0x8
    unsigned char reserved : 7;  // 0x8
};

struct NV_GPU_CLIENT_THERMAL_POLICIES_STATUS_V1 {
    unsigned long version;  // 0x0
    unsigned char numPolicies;  // 0x4
    NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_STATUS_V1 policies[4];  // 0x8
};

struct _NV_GPU_CLIENT_THERMAL_POLICIES_STATUS_V2 {
    unsigned long version;  // 0x0
    unsigned char numPolicies;  // 0x4
    _NV_GPU_CLIENT_THERMAL_POLICIES_POLICY_STATUS_V2 policies[4];  // 0x8
};

enum _NVAPI_DITHER_TYPE {
    NVAPI_DITHER_TYPE_DEFAULT,
    NVAPI_DITHER_TYPE_ENABLE,
    NVAPI_DITHER_TYPE_DISABLE,
};

enum _NVAPI_DITHER_BITS {
    NVAPI_DITHER_BITS_6BITS,
    NVAPI_DITHER_BITS_8BITS,
};

enum _NVAPI_DITHER_MODE {
    NVAPI_DITHER_MODE_DYNAMIC_ERR_ACC,
    NVAPI_DITHER_MODE_STATIC_ERR_ACC,
    NVAPI_DITHER_MODE_DYNAMIC_2X2,
    NVAPI_DITHER_MODE_STATIC_2X2,
};

enum _NVAPI_DITHER_CONTROL_CAP_MODE {
    NVAPI_DITHER_CONTROL_CAP_MODE_DYNAMIC_ERR_ACC = 1,
    NVAPI_DITHER_CONTROL_CAP_MODE_STATIC_ERR_ACC,
    NVAPI_DITHER_CONTROL_CAP_MODE_DYNAMIC_2X2 = 4,
    NVAPI_DITHER_CONTROL_CAP_MODE_STATIC_2X2 = 8,
};

enum _NVAPI_DITHER_CONTROL_CAP_BITS {
    NVAPI_DITHER_CONTROL_CAP_BITS_6BITS = 1,
    NVAPI_DITHER_CONTROL_CAP_BITS_8BITS,
};

struct _NV_GPU_DITHER_CONTROL_V1 {
    unsigned long version;  // 0x0
    _NVAPI_DITHER_TYPE ditherEnable;  // 0x4
    _NVAPI_DITHER_BITS ditherBitDepth;  // 0x8
    _NVAPI_DITHER_MODE ditherMode;  // 0xc
    unsigned long ditherBitDepths;  // 0x10
    unsigned long ditherModes;  // 0x14
};

struct _NVAPI_CSC_MATRIX {
    unsigned long useCustomMatrix : 1;  // 0x0
    unsigned long reserved : 31;  // 0x0
    float aCSCCoeff[3][4];  // 0x4
};

enum _NV_STANDARD_COLORSPACE {
    NV_STANDARD_COLORSPACE_DISABLED,
    NV_STANDARD_COLORSPACE_AUTOSELECT,
    NV_STANDARD_COLORSPACE_sRGB,
    NV_STANDARD_COLORSPACE_MONITOR_RGB,
    NV_STANDARD_COLORSPACE_ADOBE_RGB,
    NV_STANDARD_COLORSPACE_ADOBE_WIDE_GAMUT,
    NV_STANDARD_COLORSPACE_APPLE,
    NV_STANDARD_COLORSPACE_NTSC,
    NV_STANDARD_COLORSPACE_HDTV,
    NV_STANDARD_COLORSPACE_PAL,
    NV_STANDARD_COLORSPACE_DCIP3,
    NV_STANDARD_COLORSPACE_BT2020,
    NV_STANDARD_COLORSPACE_BT2020_PQ,
    NV_STANDARD_COLORSPACE_MAX,
};

enum _NV_COLORSPACE_CONVERSION_STATUS_FLAG {
    NV_COLORSPACE_CONVERSION_STATUS_FLAG_USER_MATRIX_RANGE_CLAMPED = 1,
    NV_COLORSPACE_CONVERSION_STATUS_FLAG_SW_EMULATION,
    NV_COLORSPACE_CONVERSION_STATUS_FLAG_INFOFRAME_EXT_COLORIMETRY = 4,
};

struct _NV_GPU_COLORSPACE_CONVERSION_V1 {
    unsigned long version;  // 0x0
    _NV_STANDARD_COLORSPACE sourceColorSpace;  // 0x4
    _NV_STANDARD_COLORSPACE outputColorSpace;  // 0x8
    unsigned long flags;  // 0xc
    unsigned long clientID;  // 0x10
    _NVAPI_CSC_MATRIX MatrixPre;  // 0x14
    _NVAPI_CSC_MATRIX MatrixPost;  // 0x48
};

struct _NV_COLOR_RGB {
    float Red;  // 0x0
    float Green;  // 0x4
    float Blue;  // 0x8
};

struct _NV_GPU_COLORSPACE_CONVERSION_V2 {
    unsigned long version;  // 0x0
    _NV_STANDARD_COLORSPACE sourceColorSpace;  // 0x4
    _NV_STANDARD_COLORSPACE outputColorSpace;  // 0x8
    unsigned long flags;  // 0xc
    unsigned long clientID;  // 0x10
    _NVAPI_CSC_MATRIX MatrixPre;  // 0x14
    _NVAPI_CSC_MATRIX MatrixPost;  // 0x48
    _NV_COLOR_RGB * pDeGammaLut;  // 0x80
    _NV_COLOR_RGB * pReGammaLut;  // 0x88
    void * pLutData;  // 0x90
    unsigned long lutDataSize;  // 0x98
};

enum NV_GPU_TOPOLOGY_STATUS_FLAGS {
    NV_GPU_TOPOLOGY_STATUS_OK,
    NV_GPU_TOPOLOGY_STATUS_INVALID_GPU_COUNT,
    NV_GPU_TOPOLOGY_STATUS_OS_NOT_SUPPORTED,
    NV_GPU_TOPOLOGY_STATUS_OS_ERROR = 4,
    NV_GPU_TOPOLOGY_STATUS_NO_VIDLINK = 8,
    NV_GPU_TOPOLOGY_STATUS_INSUFFICIENT_LINK_WIDTH = 16,
    NV_GPU_TOPOLOGY_STATUS_CPU_NOT_SUPPORTED = 32,
    NV_GPU_TOPOLOGY_STATUS_GPU_NOT_SUPPORTED = 64,
    NV_GPU_TOPOLOGY_STATUS_BUS_NOT_SUPPORTED = 128,
    NV_GPU_TOPOLOGY_STATUS_NON_APPROVED_CHIPSET = 256,
    NV_GPU_TOPOLOGY_STATUS_VBIOS_NOT_SUPPORTED = 512,
    NV_GPU_TOPOLOGY_STATUS_GPU_MISMATCH = 0x400,
    NV_GPU_TOPOLOGY_STATUS_ARCH_MISMATCH = 0x800,
    NV_GPU_TOPOLOGY_STATUS_IMPL_MISMATCH = 0x1000,
    NV_GPU_TOPOLOGY_STATUS_SLI_WITH_TCC_NOT_SUPPORTED = 0x2000,
    NV_GPU_TOPOLOGY_STATUS_NON_PCIE_BUS = 0x4000,
    NV_GPU_TOPOLOGY_STATUS_FB_MISMATCH = 0x8000,
    NV_GPU_TOPOLOGY_STATUS_VBIOS_MISMATCH = 0x10000,
    NV_GPU_TOPOLOGY_STATUS_QUADRO_MISMATCH = 0x20000,
    NV_GPU_TOPOLOGY_STATUS_BUS_TOPOLOGY_ERROR = 0x40000,
    NV_GPU_TOPOLOGY_STATUS_PCI_ID_MISMATCH = 0x80000,
    NV_GPU_TOPOLOGY_STATUS_CONFIGSPACE_ACCESS_ERROR = 0x100000,
    NV_GPU_TOPOLOGY_STATUS_INCONSISTENT_CONFIG_SPACE = 0x200000,
    NV_GPU_TOPOLOGY_STATUS_CONFIG_NOT_SUPPORTED = 0x400000,
    NV_GPU_TOPOLOGY_STATUS_RM_NOT_SUPPORTED = 0x800000,
    NV_GPU_TOPOLOGY_STATUS_TOPOLOGY_NOT_ALLOWED = 0x1000000,
    NV_GPU_TOPOLOGY_STATUS_MOBILE_MISMATCH = 0x2000000,
    NV_GPU_TOPOLOGY_STATUS_NO_TOPOLOGIES_IN_HYBRID_POWER_MODE = 0x4000000,
    NV_GPU_TOPOLOGY_STATUS_INSUFFICIENT_FB = 0x8000000,
    NV_GPU_TOPOLOGY_STATUS_ECC_MISMATCH = 0x10000000,
    NV_GPU_TOPOLOGY_STATUS_SLI_COOKIE_NOT_PRESENT = 0x20000000,
    NV_GPU_TOPOLOGY_STATUS_SLI_FINGER_NOT_SUPPORTED = 0x40000000,
    NV_GPU_TOPOLOGY_STATUS_SLI_WITH_ECC_NOT_SUPPORTED = -2147483648,
};

enum NV_SET_GPU_TOPOLOGY_FLAGS {
    NV_SET_GPU_TOPOLOGY_DEFER_APPLY = 1,
    NV_SET_GPU_TOPOLOGY_DEFER_3D_APP_SHUTDOWN,
    NV_SET_GPU_TOPOLOGY_DEFER_DISPLAY_RECONFIG = 4,
    NV_SET_GPU_TOPOLOGY_RELOAD_DRIVER = -2147483648,
    NV_SET_GPU_TOPOLOGY_DEFER_DISPLAY_REAPPLY = 8,
};

enum NV_GPU_TOPOLOGY_FLAGS {
    NV_GPU_TOPOLOGY_ACTIVE = 1,
    NV_GPU_TOPOLOGY_VIDLINK_PRESENT,
    NV_GPU_TOPOLOGY_MULTIGPU = 4,
    NV_GPU_TOPOLOGY_GX2_BOARD = 8,
    NV_GPU_TOPOLOGY_DYNAMIC_NOT_ALLOWED = 16,
    NV_GPU_TOPOLOGY_ACTIVE_IMPLICIT = 32,
    NV_GPU_TOPOLOGY_ENABLE_SLI_BY_DEFAULT = 64,
    NV_GPU_TOPOLOGY_ENABLE_CORELOGIC_BROADCAST = 128,
    NV_GPU_TOPOLOGY_BROADCAST = 256,
    NV_GPU_TOPOLOGY_UNICAST = 512,
    NV_GPU_TOPOLOGY_4_WAY_SLI = 0x400,
    NV_GPU_TOPOLOGY_COMPUTE = 0x10000,
    NV_GPU_TOPOLOGY_SLIMULTIMON = 0x20000,
    NV_GPU_TOPOLOGY_VIDLINK_CONNECTOR_PRESENT = 0x40000,
    NV_GPU_TOPOLOGY_VIEW_CAN_SPAN_GPUS = 0x80000,
    NV_GPU_TOPOLOGY_DRIVER_RELOADING = 0x100000,
    NV_GPU_TOPOLOGY_BASE_MOSAIC = 0x200000,
    NV_GPU_TOPOLOGY_ALLOW_SLI_MOSAIC = 0x400000,
    NV_GPU_TOPOLOGY_ALLOW_SLI_MOSAIC_ONLY = 0x800000,
};

enum NV_SLI_GROUP_FLAGS {
    NV_SLI_GROUP_ACTIVE = 1,
};

struct NV_GPU_TOPOLOGY_V1 {
    unsigned long version;  // 0x0
    unsigned long gpuCount;  // 0x4
    NvPhysicalGpuHandle__ * hPhysicalGpu[8];  // 0x8
    unsigned long displayGpuIndex;  // 0x48
    unsigned long displayOutputTargetMask;  // 0x4c
    unsigned long flags;  // 0x50
    unsigned long status;  // 0x54
};

struct NV_GPU_TOPOLOGY_V2 {
    unsigned long version;  // 0x0
    unsigned long gpuCount;  // 0x4
    NvPhysicalGpuHandle__ * hPhysicalGpu[8];  // 0x8
    unsigned long displayGpuIndex;  // 0x48
    union {
        unsigned long displayOutputTargetMask;  // 0x4c
        unsigned long displayId;  // 0x4c
    };
    unsigned long noDisplayGpuMask;  // 0x50
    unsigned long flags;  // 0x54
    unsigned long status;  // 0x58
};

struct NV_SLI_GROUP {
    unsigned long version;  // 0x0
    unsigned __int64 topologyMask;  // 0x8
    unsigned long flags;  // 0x10
};

struct NV_GPU_TOPOLOGIES_V1 {
    unsigned long version;  // 0x0
    unsigned long gpuTopoCount;  // 0x4
    NV_GPU_TOPOLOGY_V1 gpuTopo[256];  // 0x8
};

struct NV_GPU_TOPOLOGIES_V2 {
    unsigned long version;  // 0x0
    unsigned long gpuTopoCount;  // 0x4
    NV_GPU_TOPOLOGY_V1 gpuTopo[256];  // 0x8
    unsigned long sliGroupCount;  // 0x5808
    NV_SLI_GROUP sliGroup[256];  // 0x5810
};

struct NV_GPU_TOPOLOGIES {
    unsigned long version;  // 0x0
    unsigned long gpuTopoCount;  // 0x4
    NV_GPU_TOPOLOGY_V2 gpuTopo[256];  // 0x8
    unsigned long sliGroupCount;  // 0x6008
    NV_SLI_GROUP sliGroup[256];  // 0x6010
};

enum NV_I2C_SPEED {
    NVAPI_I2C_SPEED_DEFAULT,
    NVAPI_I2C_SPEED_3KHZ,
    NVAPI_I2C_SPEED_10KHZ,
    NVAPI_I2C_SPEED_33KHZ,
    NVAPI_I2C_SPEED_100KHZ,
    NVAPI_I2C_SPEED_200KHZ,
    NVAPI_I2C_SPEED_400KHZ,
};

struct NV_I2C_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned long displayMask;  // 0x4
    unsigned char bIsDDCPort;  // 0x8
    unsigned char i2cDevAddress;  // 0x9
    unsigned char * pbI2cRegAddress;  // 0x10
    unsigned long regAddrSize;  // 0x18
    unsigned char * pbData;  // 0x20
    unsigned long cbSize;  // 0x28
    unsigned long i2cSpeed;  // 0x2c
};

struct NV_I2C_INFO_V2 {
    unsigned long version;  // 0x0
    unsigned long displayMask;  // 0x4
    unsigned char bIsDDCPort;  // 0x8
    unsigned char i2cDevAddress;  // 0x9
    unsigned char * pbI2cRegAddress;  // 0x10
    unsigned long regAddrSize;  // 0x18
    unsigned char * pbData;  // 0x20
    unsigned long cbSize;  // 0x28
    unsigned long i2cSpeed;  // 0x2c
    NV_I2C_SPEED i2cSpeedKhz;  // 0x30
};

struct NV_I2C_INFO_V3 {
    unsigned long version;  // 0x0
    unsigned long displayMask;  // 0x4
    unsigned char bIsDDCPort;  // 0x8
    unsigned char i2cDevAddress;  // 0x9
    unsigned char * pbI2cRegAddress;  // 0x10
    unsigned long regAddrSize;  // 0x18
    unsigned char * pbData;  // 0x20
    unsigned long cbSize;  // 0x28
    unsigned long i2cSpeed;  // 0x2c
    NV_I2C_SPEED i2cSpeedKhz;  // 0x30
    unsigned char portId;  // 0x34
    unsigned long bIsPortIdSet;  // 0x38
};

struct NV_I2C_INFO_EX {
    unsigned long flags;  // 0x0
    unsigned long encrClientID;  // 0x4
};

struct NV_NVAPI_GET_DP_DONGLE_INFO {
    unsigned long version;  // 0x0
    struct {
        unsigned long displayMask;
    } input;
    struct {
        unsigned long isDP2DVI : 1;
        unsigned long isDP2HDMI : 1;
        unsigned long isDMS592DVI : 1;
        unsigned long isDMS592VGA : 1;
        unsigned long isDP2VGA : 1;
        unsigned long isDP2DVIActive : 1;
        unsigned long isDP2HDMIActive : 1;
        unsigned long reserved : 25;
    } output;
};

struct _NV_GPU_VOLTAGE_DOMAIN_INFO_V1 {
    _NV_GPU_PERF_VOLTAGE_INFO_DOMAIN_ID domainId;  // 0x0
    unsigned long stepSizeuV;  // 0x4
};

struct _NV_GPU_VOLTAGE_DOMAINS_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned long flags;  // 0x4
    unsigned long numDomains;  // 0x8
    _NV_GPU_VOLTAGE_DOMAIN_INFO_V1 domains[16];  // 0xc
};

struct NV_GPU_VOLTAGE_DOMAIN_STATUS_V1 {
    _NV_GPU_PERF_VOLTAGE_INFO_DOMAIN_ID domainId;  // 0x0
    unsigned long voltageuV;  // 0x4
};

struct NV_GPU_VOLTAGE_DOMAINS_STATUS_V1 {
    unsigned long version;  // 0x0
    unsigned long flags;  // 0x4
    unsigned long numDomains;  // 0x8
    NV_GPU_VOLTAGE_DOMAIN_STATUS_V1 domains[16];  // 0xc
};

enum NV_GPU_CLIENT_POWER_TOPOLOGY_CHANNEL_ID {
    NV_GPU_CLIENT_POWER_TOPOLOGY_CHANNEL_ID_TOTAL_GPU_POWER,
    NV_GPU_CLIENT_POWER_TOPOLOGY_CHANNEL_ID_NORMALIZED_TOTAL_POWER,
};

struct NV_GPU_CLIENT_POWER_TOPOLOGY_CHANNEL_INFO_V1 {
    NV_GPU_CLIENT_POWER_TOPOLOGY_CHANNEL_ID channelId;  // 0x0
};

struct NV_GPU_CLIENT_POWER_TOPOLOGY_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned char bSupported;  // 0x4
    unsigned char numChannels;  // 0x5
    NV_GPU_CLIENT_POWER_TOPOLOGY_CHANNEL_INFO_V1 channels[4];  // 0x8
};

struct NV_GPU_CLIENT_POWER_READING_V1 {
    unsigned long bMilliWattValid : 1;  // 0x0
    unsigned long reserved : 31;  // 0x0
    unsigned long mp;  // 0x4
    unsigned long mW;  // 0x8
};

struct NV_GPU_CLIENT_POWER_TOPOLOGY_CHANNEL_STATUS_V1 {
    NV_GPU_CLIENT_POWER_TOPOLOGY_CHANNEL_ID channelId;  // 0x0
    NV_GPU_CLIENT_POWER_READING_V1 power;  // 0x4
};

struct NV_GPU_CLIENT_POWER_TOPOLOGY_STATUS_V1 {
    unsigned long version;  // 0x0
    unsigned char numChannels;  // 0x4
    NV_GPU_CLIENT_POWER_TOPOLOGY_CHANNEL_STATUS_V1 channels[4];  // 0x8
};

enum NV_GPU_CLIENT_POWER_POLICIES_POLICY_ID {
    NV_GPU_CLIENT_POWER_POLICIES_POLICY_TOTAL_GPU_POWER,
};

struct NV_GPU_CLIENT_POWER_POLICIES_POLICY_INFO_V1 {
    NV_GPU_CLIENT_POWER_POLICIES_POLICY_ID policyId;  // 0x0
    NV_GPU_CLIENT_POWER_TOPOLOGY_CHANNEL_ID channelId;  // 0x4
    NV_GPU_CLIENT_POWER_READING_V1 powerLimitMin;  // 0x8
    NV_GPU_CLIENT_POWER_READING_V1 powerLimitDefault;  // 0x14
    NV_GPU_CLIENT_POWER_READING_V1 powerLimitMax;  // 0x20
};

struct NV_GPU_CLIENT_POWER_POLICIES_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned char bSupported;  // 0x4
    unsigned char numPolicies;  // 0x5
    NV_GPU_CLIENT_POWER_POLICIES_POLICY_INFO_V1 policies[4];  // 0x8
};

struct NV_GPU_CLIENT_POWER_POLICIES_POLICY_STATUS_V1 {
    NV_GPU_CLIENT_POWER_POLICIES_POLICY_ID policyId;  // 0x0
    NV_GPU_CLIENT_POWER_READING_V1 powerLimit;  // 0x4
};

struct NV_GPU_CLIENT_POWER_POLICIES_STATUS_V1 {
    unsigned long version;  // 0x0
    unsigned char numPolicies;  // 0x4
    NV_GPU_CLIENT_POWER_POLICIES_POLICY_STATUS_V1 policies[4];  // 0x8
};

enum NVAPI_GPU_WORKSTATION_FEATURE_MASK {
    NVAPI_GPU_WORKSTATION_FEATURE_MASK_SWAPGROUP = 1,
    NVAPI_GPU_WORKSTATION_FEATURE_MASK_STEREO = 16,
    NVAPI_GPU_WORKSTATION_FEATURE_MASK_WARPING = 256,
    NVAPI_GPU_WORKSTATION_FEATURE_MASK_PIXINTENSITY = 512,
    NVAPI_GPU_WORKSTATION_FEATURE_MASK_GRAYSCALE = 0x400,
    NVAPI_GPU_WORKSTATION_FEATURE_MASK_BPC10 = 0x1000,
};

enum NVAPI_GPIO_DIRECTION {
    NVAPI_GPIO_DIRECTION_INPUT,
    NVAPI_GPIO_DIRECTION_OUTPUT,
};

struct NV_GPU_GPIO_LEGAL_PINS {
    unsigned long version;  // 0x0
    unsigned long gpioPinCount;  // 0x4
    unsigned long gpioLegalPins[32];  // 0x8
};

struct NV_GPU_GPIO_PIN_DATA {
    unsigned long version;  // 0x0
    unsigned long gpioPinNumber;  // 0x4
    unsigned long gpioDataReadWrite;  // 0x8
    NVAPI_GPIO_DIRECTION gpioDirection;  // 0xc
};

enum _NV_GPU_HDCP_FUSE_STATE {
    NV_GPU_HDCP_FUSE_STATE_UNKNOWN,
    NV_GPU_HDCP_FUSE_STATE_DISABLED,
    NV_GPU_HDCP_FUSE_STATE_ENABLED,
};

enum _NV_GPU_HDCP_KEY_SOURCE {
    NV_GPU_HDCP_KEY_SOURCE_UNKNOWN,
    NV_GPU_HDCP_KEY_SOURCE_NONE,
    NV_GPU_HDCP_KEY_SOURCE_CRYPTO_ROM,
    NV_GPU_HDCP_KEY_SOURCE_SBIOS,
    NV_GPU_HDCP_KEY_SOURCE_I2C_ROM,
    NV_GPU_HDCP_KEY_SOURCE_FUSES,
};

enum _NV_GPU_HDCP_KEY_SOURCE_STATE {
    NV_GPU_HDCP_KEY_SOURCE_STATE_UNKNOWN,
    NV_GPU_HDCP_KEY_SOURCE_STATE_ABSENT,
    NV_GPU_HDCP_KEY_SOURCE_STATE_PRESENT,
};

struct NV_GPU_GET_HDCP_SUPPORT_STATUS {
    unsigned long version;  // 0x0
    _NV_GPU_HDCP_FUSE_STATE hdcpFuseState;  // 0x4
    _NV_GPU_HDCP_KEY_SOURCE hdcpKeySource;  // 0x8
    _NV_GPU_HDCP_KEY_SOURCE_STATE hdcpKeySourceState;  // 0xc
};

struct NV_PCLK_RANGE {
    unsigned long uMaxPixClk;  // 0x0
    unsigned long uMinPixClk;  // 0x4
};

struct NV_GET_PCLK {
    unsigned long uOrgPixelClock;  // 0x0
    unsigned long uCurrPixelClock;  // 0x4
    unsigned long uCurrSpreadSpectrum;  // 0x8
    NV_PCLK_RANGE uFineAdjustBounds;  // 0xc
    NV_PCLK_RANGE uCourseAdjustBounds;  // 0x14
};

struct NV_SET_PCLK {
    NV_PCLK_RANGE uAllowedRanges[10];  // 0x0
    NV_PCLK_RANGE uDisallowedRanges[10];  // 0x50
};

enum NV_GPS_PS_STATUS {
    NV_GPS_PS_DISABLED,
    NV_GPS_PS_ENABLED,
    NV_GPS_PS_NOT_SUPPORTED,
};

enum NV_GPS_SENSOR_INDEX {
    NV_GPS_SENSOR_INDEX_TGPU_LIMIT = 9,
    NV_GPS_SENSOR_INDEX_PDTS_LIMIT,
    NV_GPS_SENSOR_INDEX_SFAN_LIMIT,
    NV_GPS_SENSOR_INDEX_SKNT_LIMIT,
    NV_GPS_SENSOR_INDEX_CPUE_LIMIT,
    NV_GPS_SENSOR_INDEX_TMP1_LIMIT,
    NV_GPS_SENSOR_INDEX_TMP2_LIMIT,
};

enum NV_GPS_THERM_LIMIT_SRC {
    NV_GPS_THERM_LIMIT_SRC_USER_LIMITED = 1,
    NV_GPS_THERM_LIMIT_SRC_SBIOS_LIMITED,
    NV_GPS_THERM_LIMIT_SRC_SBIOS_UNLIMITED,
    NV_GPS_THERM_LIMIT_SRC_SBIOS_NOT_SUPPORTED,
    NV_GPS_THERM_LIMIT_SRC_USER_DISABLED,
};

struct _NV_GPS_GET_THERMAL_LIMIT_PARM {
    unsigned long version;  // 0x0
    NV_GPS_SENSOR_INDEX sensorIndex;  // 0x4
    unsigned long limit;  // 0x8
    unsigned long lowerBound;  // 0xc
    unsigned long upperBound;  // 0x10
    NV_GPS_THERM_LIMIT_SRC limitSource;  // 0x14
};

struct _NV_GPS_SET_THERMAL_LIMIT_PARM {
    unsigned long version;  // 0x0
    NV_GPS_SENSOR_INDEX sensorIndex;  // 0x4
    unsigned long newLimit;  // 0x8
};

enum GPS_PSC_SB0_INDEX {
    GPS_PSC_SB0_PS_SID,
    GPS_PSC_SB0_PS_ENABLE,
    GPS_PSC_SB0_CPU_PSTATE_CAP = 5,
    GPS_PSC_SB0_CPU_TSTATE_CAP = 7,
    GPS_PSC_SB0_GPU_UTIL = 9,
    GPS_PSC_SB0_GPU_TEMP = 15,
    GPS_PSC_SB0_TC_TRGT_TEMP,
    GPS_PSC_SB0_PM1_STATE_AVAIL = 18,
    GPS_PSC_SB0_TDP_IDX,
    GPS_PSC_SB0_GPU_VPSTATE = 24,
    GPS_PSC_SB0_GPU_VPSTATE_CAP,
    GPS_PSC_SB0_TGPU_CURR_VALUE,
};

struct _NV_GPS_GET_PERF_SENSOR_COUNTERS_PARAM_V1 {
    unsigned long version;  // 0x0
    unsigned long objHndl;  // 0x4
    unsigned short blockId;  // 0x8
    unsigned long nextExpectedSampleTime;  // 0xc
    unsigned long countersReq;  // 0x10
    unsigned long countersReturned;  // 0x14
    unsigned long counterBlock[32];  // 0x18
};

enum _NV_ECC_CONFIGURATION {
    NV_ECC_CONFIGURATION_NOT_SUPPORTED,
    NV_ECC_CONFIGURATION_DEFERRED,
    NV_ECC_CONFIGURATION_IMMEDIATE,
};

struct NV_GPU_ECC_STATUS_INFO {
    unsigned long version;  // 0x0
    unsigned long isSupported : 1;  // 0x4
    _NV_ECC_CONFIGURATION configurationOptions;  // 0x8
    unsigned long isEnabled : 1;  // 0xc
};

struct NV_GPU_ECC_ERROR_INFO {
    unsigned long version;  // 0x0
    struct {
        unsigned __int64 singleBitErrors;
        unsigned __int64 doubleBitErrors;
    } current;
    struct {
        unsigned __int64 singleBitErrors;
        unsigned __int64 doubleBitErrors;
    } aggregate;
};

struct NV_GPU_ECC_CONFIGURATION_INFO {
    unsigned long version;  // 0x0
    unsigned long isEnabled : 1;  // 0x4
    unsigned long isEnabledByDefault : 1;  // 0x4
};

enum NV_EVENT_TYPE {
    NV_EVENT_TYPE_NONE,
    NV_EVENT_TYPE_FAN_SPEED_CHANGE,
    NV_EVENT_TYPE_THERMAL_CHANGE,
    NV_EVENT_TYPE_HOTPLUG_UNPLUG,
    NV_EVENT_TYPE_HDCP_LINK_FAILED,
};

enum NV_EVENT_LEVEL {
    UNKNOWN_LEVEL,
    NORMAL_LEVEL,
    WARNING_LEVEL,
    CRITICAL_LEVEL,
};

struct NV_EVENT_REGISTER_CALLBACK {
    unsigned long version;  // 0x0
    NV_EVENT_TYPE eventId;  // 0x4
    void * callbackParam;  // 0x8
    union {
        void (*nvThermalCallback)(NvPhysicalGpuHandle__ *, NV_EVENT_LEVEL, void *);
        void (*nvFanSpeedCallback)(NvPhysicalGpuHandle__ *, NV_EVENT_LEVEL, void *);
        void (*nvHPDCallback)(unsigned long, unsigned long, void *);
        void (*nvHDCPCallback)(unsigned long, unsigned long, void *);
    } nvCallBackFunc;
};

struct NV_SCANOUT_INTENSITY_DATA_V1 {
    unsigned long version;  // 0x0
    unsigned long width;  // 0x4
    unsigned long height;  // 0x8
    float * blendingTexture;  // 0x10
};

struct NV_SCANOUT_INTENSITY_DATA_V2 {
    unsigned long version;  // 0x0
    unsigned long width;  // 0x4
    unsigned long height;  // 0x8
    float * blendingTexture;  // 0x10
    float * offsetTexture;  // 0x18
    unsigned long offsetTexChannels;  // 0x20
};

struct _NV_SCANOUT_INTENSITY_STATE_DATA {
    unsigned long version;  // 0x0
    unsigned long bEnabled;  // 0x4
};

enum NV_GPU_WARPING_VERTICE_FORMAT {
    NV_GPU_WARPING_VERTICE_FORMAT_TRIANGLESTRIP_XYUVRQ,
    NV_GPU_WARPING_VERTICE_FORMAT_TRIANGLES_XYUVRQ,
};

struct NV_SCANOUT_WARPING_DATA {
    unsigned long version;  // 0x0
    float * vertices;  // 0x8
    NV_GPU_WARPING_VERTICE_FORMAT vertexFormat;  // 0x10
    int numVertices;  // 0x14
    NvSBox * textureRect;  // 0x18
};

struct _NV_SCANOUT_WARPING_STATE_DATA {
    unsigned long version;  // 0x0
    unsigned long bEnabled;  // 0x4
};

enum NV_GPU_SCANOUT_COMPOSITION_PARAMETER {
    NV_GPU_SCANOUT_COMPOSITION_PARAMETER_WARPING_RESAMPLING_METHOD,
};

enum NV_GPU_SCANOUT_COMPOSITION_PARAMETER_VALUE {
    NV_GPU_SCANOUT_COMPOSITION_PARAMETER_SET_TO_DEFAULT,
    NV_GPU_SCANOUT_COMPOSITION_PARAMETER_VALUE_WARPING_RESAMPLING_METHOD_BILINEAR = 256,
    NV_GPU_SCANOUT_COMPOSITION_PARAMETER_VALUE_WARPING_RESAMPLING_METHOD_BICUBIC_TRIANGULAR,
    NV_GPU_SCANOUT_COMPOSITION_PARAMETER_VALUE_WARPING_RESAMPLING_METHOD_BICUBIC_BELL_SHAPED,
    NV_GPU_SCANOUT_COMPOSITION_PARAMETER_VALUE_WARPING_RESAMPLING_METHOD_BICUBIC_BSPLINE,
    NV_GPU_SCANOUT_COMPOSITION_PARAMETER_VALUE_WARPING_RESAMPLING_METHOD_BICUBIC_ADAPTIVE_TRIANGULAR,
    NV_GPU_SCANOUT_COMPOSITION_PARAMETER_VALUE_WARPING_RESAMPLING_METHOD_BICUBIC_ADAPTIVE_BELL_SHAPED,
    NV_GPU_SCANOUT_COMPOSITION_PARAMETER_VALUE_WARPING_RESAMPLING_METHOD_BICUBIC_ADAPTIVE_BSPLINE,
};

struct _NV_SCANOUT_INFORMATION {
    unsigned long version;  // 0x0
    NvSBox sourceDesktopRect;  // 0x4
    NvSBox sourceViewportRect;  // 0x14
    NvSBox targetViewportRect;  // 0x24
    unsigned long targetDisplayWidth;  // 0x34
    unsigned long targetDisplayHeight;  // 0x38
    unsigned long cloneImportance;  // 0x3c
    _NV_ROTATE sourceToTargetRotation;  // 0x40
};

enum _NVAPI_GPU_PERF_DECREASE {
    NV_GPU_PERF_DECREASE_NONE,
    NV_GPU_PERF_DECREASE_REASON_THERMAL_PROTECTION,
    NV_GPU_PERF_DECREASE_REASON_POWER_CONTROL,
    NV_GPU_PERF_DECREASE_REASON_AC_BATT = 4,
    NV_GPU_PERF_DECREASE_REASON_API_TRIGGERED = 8,
    NV_GPU_PERF_DECREASE_REASON_INSUFFICIENT_POWER = 16,
    NV_GPU_PERF_DECREASE_REASON_UNKNOWN = -2147483648,
};

enum _NV_GPU_ILLUMINATION_ATTRIB {
    NV_GPU_IA_LOGO_BRIGHTNESS,
    NV_GPU_IA_SLI_BRIGHTNESS,
};

struct _NV_GPU_QUERY_ILLUMINATION_SUPPORT_PARM_V1 {
    unsigned long version;  // 0x0
    NvPhysicalGpuHandle__ * hPhysicalGpu;  // 0x8
    _NV_GPU_ILLUMINATION_ATTRIB Attribute;  // 0x10
    unsigned long bSupported;  // 0x14
};

struct _NV_GPU_GET_ILLUMINATION_PARM_V1 {
    unsigned long version;  // 0x0
    NvPhysicalGpuHandle__ * hPhysicalGpu;  // 0x8
    _NV_GPU_ILLUMINATION_ATTRIB Attribute;  // 0x10
    unsigned long Value;  // 0x14
};

struct _NV_GPU_SET_ILLUMINATION_PARM_V1 {
    unsigned long version;  // 0x0
    NvPhysicalGpuHandle__ * hPhysicalGpu;  // 0x8
    _NV_GPU_ILLUMINATION_ATTRIB Attribute;  // 0x10
    unsigned long Value;  // 0x14
};

enum _NV_LEVEL_INFO {
    NVAPI_PWR_MZR_HARD_LIMIT_MAX = 1,
    NVAPI_PWR_MZR_HARD_LIMIT_BAL,
    NVAPI_PWR_MZR_MAX_BATT,
    NVAPI_PWR_MZR_SOFT_LIMIT_MAX,
    NVAPI_PWR_MZR_SOFT_LIMIT_BAL,
    NVAPI_ADC_OFF,
    NVAPI_ADC_ON,
};

enum _NV_PWR_SOURCE_INFO {
    NVAPI_PWR_SOURCE_AC = 1,
    NVAPI_PWR_SOURCE_BATT,
};

enum _NV_SELECT_INFO {
    NVAPI_INDEX_PWR_MZR_HARD = 1,
    NVAPI_INDEX_PWR_MZR_SOFT,
    NVAPI_INDEX_ADC,
};

enum _NV_VIRTUALIZATION_MODE {
    NV_VIRTUALIZATION_MODE_NONE,
    NV_VIRTUALIZATION_MODE_NMOS,
    NV_VIRTUALIZATION_MODE_VGX,
};

struct _NV_GPU_VIRTUALIZATION_INFO {
    unsigned long version;  // 0x0
    _NV_VIRTUALIZATION_MODE virtualizationMode;  // 0x4
    unsigned long reserved;  // 0x8
};

enum NV_GPU_CLIENT_FAN_POLICIES_POLICY_ID {
    NV_GPU_CLIENT_FAN_POLICIES_POLICY_NONE,
    NV_GPU_CLIENT_FAN_POLICIES_POLICY_GPU,
};

struct _NV_GPU_CLIENT_FAN_POLICIES_POLICY_INFO_V1 {
    unsigned long version;  // 0x0
    NV_GPU_CLIENT_FAN_POLICIES_POLICY_ID policyId;  // 0x4
    unsigned long fanStopFeatureSupported : 1;  // 0x8
    unsigned long fanStopFeatureEnableDefault : 1;  // 0x8
    unsigned long reserved : 30;  // 0x8
};

struct _NV_GPU_CLIENT_FAN_POLICIES_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned long isSupported : 1;  // 0x4
    unsigned long reserved : 31;  // 0x4
    unsigned char numPolicies;  // 0x8
    _NV_GPU_CLIENT_FAN_POLICIES_POLICY_INFO_V1 policies[4];  // 0xc
};

struct _NV_GPU_CLIENT_FAN_POLICIES_POLICY_STATUS_V1 {
    unsigned long version;  // 0x0
    NV_GPU_CLIENT_FAN_POLICIES_POLICY_ID policyId;  // 0x4
    unsigned long fanStopFeatureActive : 1;  // 0x8
    unsigned long reserved : 31;  // 0x8
};

struct _NV_GPU_CLIENT_FAN_POLICIES_STATUS_V1 {
    unsigned long version;  // 0x0
    unsigned char numPolicies;  // 0x4
    _NV_GPU_CLIENT_FAN_POLICIES_POLICY_STATUS_V1 policies[4];  // 0x8
};

struct _NV_GPU_CLIENT_FAN_POLICIES_POLICY_CONTROL_V1 {
    unsigned long version;  // 0x0
    NV_GPU_CLIENT_FAN_POLICIES_POLICY_ID policyId;  // 0x4
    unsigned long fanStopFeatureEnable : 1;  // 0x8
    unsigned long reserved : 31;  // 0x8
};

struct _NV_GPU_CLIENT_FAN_POLICIES_CONTROL_V1 {
    unsigned long version;  // 0x0
    unsigned char numPolicies;  // 0x4
    _NV_GPU_CLIENT_FAN_POLICIES_POLICY_CONTROL_V1 policies[4];  // 0x8
};

struct _NV_DISPLAY_PORT_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned long dpcd_ver;  // 0x4
    _NV_DP_LINK_RATE maxLinkRate;  // 0x8
    _NV_DP_LANE_COUNT maxLaneCount;  // 0xc
    _NV_DP_LINK_RATE curLinkRate;  // 0x10
    _NV_DP_LANE_COUNT curLaneCount;  // 0x14
    _NV_DP_COLOR_FORMAT colorFormat;  // 0x18
    _NV_DP_DYNAMIC_RANGE dynamicRange;  // 0x1c
    _NV_DP_COLORIMETRY colorimetry;  // 0x20
    _NV_DP_BPC bpc;  // 0x24
    unsigned long isDp : 1;  // 0x28
    unsigned long isInternalDp : 1;  // 0x28
    unsigned long isColorCtrlSupported : 1;  // 0x28
    unsigned long is6BPCSupported : 1;  // 0x28
    unsigned long is8BPCSupported : 1;  // 0x28
    unsigned long is10BPCSupported : 1;  // 0x28
    unsigned long is12BPCSupported : 1;  // 0x28
    unsigned long is16BPCSupported : 1;  // 0x28
    unsigned long isYCrCb422Supported : 1;  // 0x28
    unsigned long isYCrCb444Supported : 1;  // 0x28
    unsigned long isRgb444SupportedOnCurrentMode : 1;  // 0x28
    unsigned long isYCbCr444SupportedOnCurrentMode : 1;  // 0x28
    unsigned long isYCbCr422SupportedOnCurrentMode : 1;  // 0x28
    unsigned long is6BPCSupportedOnCurrentMode : 1;  // 0x28
    unsigned long is8BPCSupportedOnCurrentMode : 1;  // 0x28
    unsigned long is10BPCSupportedOnCurrentMode : 1;  // 0x28
    unsigned long is12BPCSupportedOnCurrentMode : 1;  // 0x28
    unsigned long is16BPCSupportedOnCurrentMode : 1;  // 0x28
    unsigned long reserved : 14;  // 0x28
};

struct NV_DISPLAY_PORT_CONFIG {
    unsigned long version;  // 0x0
    _NV_DP_LINK_RATE linkRate;  // 0x4
    _NV_DP_LANE_COUNT laneCount;  // 0x8
    _NV_DP_COLOR_FORMAT colorFormat;  // 0xc
    _NV_DP_DYNAMIC_RANGE dynamicRange;  // 0x10
    _NV_DP_COLORIMETRY colorimetry;  // 0x14
    _NV_DP_BPC bpc;  // 0x18
    unsigned long isHPD : 1;  // 0x1c
    unsigned long isSetDeferred : 1;  // 0x1c
    unsigned long isChromaLpfOff : 1;  // 0x1c
    unsigned long isDitherOff : 1;  // 0x1c
    unsigned long testLinkTrain : 1;  // 0x1c
    unsigned long testColorChange : 1;  // 0x1c
};

struct _NV_HDMI_SUPPORT_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned long isGpuHDMICapable : 1;  // 0x4
    unsigned long isMonUnderscanCapable : 1;  // 0x4
    unsigned long isMonBasicAudioCapable : 1;  // 0x4
    unsigned long isMonYCbCr444Capable : 1;  // 0x4
    unsigned long isMonYCbCr422Capable : 1;  // 0x4
    unsigned long isMonxvYCC601Capable : 1;  // 0x4
    unsigned long isMonxvYCC709Capable : 1;  // 0x4
    unsigned long isMonHDMI : 1;  // 0x4
    unsigned long reserved : 24;  // 0x4
    unsigned long EDID861ExtRev;  // 0x8
};

struct _NV_HDMI_SUPPORT_INFO_V2 {
    unsigned long version;  // 0x0
    unsigned long isGpuHDMICapable : 1;  // 0x4
    unsigned long isMonUnderscanCapable : 1;  // 0x4
    unsigned long isMonBasicAudioCapable : 1;  // 0x4
    unsigned long isMonYCbCr444Capable : 1;  // 0x4
    unsigned long isMonYCbCr422Capable : 1;  // 0x4
    unsigned long isMonxvYCC601Capable : 1;  // 0x4
    unsigned long isMonxvYCC709Capable : 1;  // 0x4
    unsigned long isMonHDMI : 1;  // 0x4
    unsigned long isMonsYCC601Capable : 1;  // 0x4
    unsigned long isMonAdobeYCC601Capable : 1;  // 0x4
    unsigned long isMonAdobeRGBCapable : 1;  // 0x4
    unsigned long reserved : 21;  // 0x4
    unsigned long EDID861ExtRev;  // 0x8
};

enum NV_HDMI_STEREO_TYPE {
    NV_HDMI_STEREO_3D_NONE,
    NV_STEREO_NVISION,
    NV_HDMI_STEREO_3D_FRAME_PACKING,
    NV_HDMI_STEREO_3D_FRAME_PACKING_INT,
    NV_HDMI_STEREO_3D_LINE_ALT,
    NV_HDMI_STEREO_3D_SIDE_BY_SIDE_FULL,
    NV_HDMI_STEREO_3D_SIDE_BY_SIDE_HALF_HORIZONTAIL_ODD_LEFT_ODD_RIGHT,
    NV_HDMI_STEREO_3D_SIDE_BY_SIDE_HALF_HORIZONTAIL_ODD_LEFT_EVEN_RIGHT,
    NV_HDMI_STEREO_3D_SIDE_BY_SIDE_HALF_HORIZONTAIL_EVEN_LEFT_ODD_RIGHT,
    NV_HDMI_STEREO_3D_SIDE_BY_SIDE_HALF_HORIZONTAIL_EVEN_LEFT_EVEN_RIGHT,
    NV_HDMI_STEREO_3D_SIDE_BY_SIDE_HALF_QUINCUX_ODD_LEFT_ODD_RIGHT,
    NV_HDMI_STEREO_3D_SIDE_BY_SIDE_HALF_QUINCUX_ODD_LEFT_EVEN_RIGHT,
    NV_HDMI_STEREO_3D_SIDE_BY_SIDE_HALF_QUINCUX_EVEN_LEFT_ODD_RIGHT,
    NV_HDMI_STEREO_3D_SIDE_BY_SIDE_HALF_QUINCUX_EVEN_LEFT_EVEN_RIGHT,
    NV_HDMI_STEREO_3D_FIELD_ALT,
    NV_HDMI_STEREO_3D_L_DEPTH,
    NV_HDMI_STEREO_3D_L_DEPTH_GFX,
    NV_HDMI_STEREO_3D_ANY = 255,
};

struct NV_HDMI_STEREO_MODE {
    unsigned short HVisible;  // 0x0
    unsigned short VVisible;  // 0x2
    unsigned short HActive;  // 0x4
    unsigned short VActive;  // 0x6
    unsigned short VActiveSpace[2];  // 0x8
    unsigned short rr;  // 0xc
    NV_HDMI_STEREO_TYPE stereoType;  // 0x10
};

struct NV_HDMI_STEREO_MODES_LIST_V1 {
    unsigned long version;  // 0x0
    unsigned long displayId;  // 0x4
    unsigned short enumIndex;  // 0x8
    unsigned short count;  // 0xa
    unsigned long width;  // 0xc
    unsigned long height;  // 0x10
    unsigned long refreshRate;  // 0x14
    unsigned long bMatchDimension : 1;  // 0x18
    unsigned long bMatchRR : 1;  // 0x18
    unsigned long bPassThroughMode : 1;  // 0x18
    unsigned long reserved : 29;  // 0x18
    unsigned short numberOfModes;  // 0x1c
    NV_HDMI_STEREO_MODE modeList[256];  // 0x20
};

enum _NV_INFOFRAME_TYPE {
    NV_INFOFRAME_TYPE_AVI = 2,
    NV_INFOFRAME_TYPE_SPD,
    NV_INFOFRAME_TYPE_AUDIO,
    NV_INFOFRAME_TYPE_MS,
};

struct NV_INFOFRAME_HEADER {
    unsigned char type;  // 0x0
    unsigned char version;  // 0x1
    unsigned char length;  // 0x2
};

struct NV_AUDIO_INFOFRAME {
    unsigned char channelCount : 3;  // 0x0
    unsigned char rsvd_bits_byte1 : 1;  // 0x0
    unsigned char codingType : 4;  // 0x0
    unsigned char sampleSize : 2;  // 0x1
    unsigned char sampleRate : 3;  // 0x1
    unsigned char rsvd_bits_byte2 : 3;  // 0x1
    unsigned char codingExtensionType : 5;  // 0x2
    unsigned char rsvd_bits_byte3 : 3;  // 0x2
    unsigned char speakerPlacement;  // 0x3
    unsigned char lfePlaybackLevel : 2;  // 0x4
    unsigned char rsvd_bits_byte5 : 1;  // 0x4
    unsigned char levelShift : 4;  // 0x4
    unsigned char downmixInhibit : 1;  // 0x4
    unsigned char rsvd_byte6;  // 0x5
    unsigned char rsvd_byte7;  // 0x6
    unsigned char rsvd_byte8;  // 0x7
    unsigned char rsvd_byte9;  // 0x8
    unsigned char rsvd_byte10;  // 0x9
};

struct NV_VIDEO_INFOFRAME {
    unsigned char scanInfo : 2;  // 0x0
    unsigned char barInfo : 2;  // 0x0
    unsigned char activeFormatInfoPresent : 1;  // 0x0
    unsigned char colorSpace : 2;  // 0x0
    unsigned char rsvd_bits_byte1 : 1;  // 0x0
    unsigned char activeFormatAspectRatio : 4;  // 0x1
    unsigned char picAspectRatio : 2;  // 0x1
    unsigned char colorimetry : 2;  // 0x1
    unsigned char nonuniformScaling : 2;  // 0x2
    unsigned char rgbQuantizationRange : 2;  // 0x2
    unsigned char extendedColorimetry : 3;  // 0x2
    unsigned char itContent : 1;  // 0x2
    unsigned char vic : 7;  // 0x3
    unsigned char rsvd_bits_byte4 : 1;  // 0x3
    unsigned char pixelRepeat : 4;  // 0x4
    unsigned char contentTypes : 2;  // 0x4
    unsigned char yccQuantizationRange : 2;  // 0x4
    unsigned char topBarLow;  // 0x5
    unsigned char topBarHigh;  // 0x6
    unsigned char bottomBarLow;  // 0x7
    unsigned char bottomBarHigh;  // 0x8
    unsigned char leftBarLow;  // 0x9
    unsigned char leftBarHigh;  // 0xa
    unsigned char rightBarLow;  // 0xb
    unsigned char rightBarHigh;  // 0xc
};

struct NV_INFOFRAME {
    NV_INFOFRAME_HEADER header;  // 0x0
    union {
        NV_AUDIO_INFOFRAME audio;
        NV_VIDEO_INFOFRAME video;
    } u;
};

struct _NV_INFOFRAME_STATE {
    unsigned long bDisabled : 1;  // 0x0
    unsigned long bDriverCtrl : 1;  // 0x0
    unsigned long reserved : 30;  // 0x0
};

enum NV_INFOFRAME_CMD {
    NV_INFOFRAME_CMD_GET_DEFAULT,
    NV_INFOFRAME_CMD_RESET,
    NV_INFOFRAME_CMD_GET,
    NV_INFOFRAME_CMD_SET,
    NV_INFOFRAME_CMD_GET_OVERRIDE,
    NV_INFOFRAME_CMD_SET_OVERRIDE,
    NV_INFOFRAME_CMD_GET_PROPERTY,
    NV_INFOFRAME_CMD_SET_PROPERTY,
};

enum NV_INFOFRAME_PROPERTY_MODE {
    NV_INFOFRAME_PROPERTY_MODE_AUTO,
    NV_INFOFRAME_PROPERTY_MODE_ENABLE,
    NV_INFOFRAME_PROPERTY_MODE_DISABLE,
    NV_INFOFRAME_PROPERTY_MODE_ALLOW_OVERRIDE,
};

enum NV_INFOFRAME_PROPERTY_BLACKLIST {
    NV_INFOFRAME_PROPERTY_BLACKLIST_FALSE,
    NV_INFOFRAME_PROPERTY_BLACKLIST_TRUE,
};

struct NV_INFOFRAME_PROPERTY {
    unsigned long mode : 4;  // 0x0
    unsigned long blackList : 2;  // 0x0
    unsigned long reserved : 10;  // 0x0
    unsigned long version : 8;  // 0x0
    unsigned long length : 8;  // 0x0
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_SCANINFO {
    NV_INFOFRAME_FIELD_VALUE_AVI_SCANINFO_NODATA,
    NV_INFOFRAME_FIELD_VALUE_AVI_SCANINFO_OVERSCAN,
    NV_INFOFRAME_FIELD_VALUE_AVI_SCANINFO_UNDERSCAN,
    NV_INFOFRAME_FIELD_VALUE_AVI_SCANINFO_FUTURE,
    NV_INFOFRAME_FIELD_VALUE_AVI_SCANINFO_AUTO = 7,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_BARDATA {
    NV_INFOFRAME_FIELD_VALUE_AVI_BARDATA_NOT_PRESENT,
    NV_INFOFRAME_FIELD_VALUE_AVI_BARDATA_VERTICAL_PRESENT,
    NV_INFOFRAME_FIELD_VALUE_AVI_BARDATA_HORIZONTAL_PRESENT,
    NV_INFOFRAME_FIELD_VALUE_AVI_BARDATA_BOTH_PRESENT,
    NV_INFOFRAME_FIELD_VALUE_AVI_BARDATA_AUTO = 7,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_ACTIVEFORMATINFO {
    NV_INFOFRAME_FIELD_VALUE_AVI_AFI_ABSENT,
    NV_INFOFRAME_FIELD_VALUE_AVI_AFI_PRESENT,
    NV_INFOFRAME_FIELD_VALUE_AVI_AFI_AUTO = 3,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_COLORFORMAT {
    NV_INFOFRAME_FIELD_VALUE_AVI_COLORFORMAT_RGB,
    NV_INFOFRAME_FIELD_VALUE_AVI_COLORFORMAT_YCbCr422,
    NV_INFOFRAME_FIELD_VALUE_AVI_COLORFORMAT_YCbCr444,
    NV_INFOFRAME_FIELD_VALUE_AVI_COLORFORMAT_FUTURE,
    NV_INFOFRAME_FIELD_VALUE_AVI_COLORFORMAT_AUTO = 7,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_F17 {
    NV_INFOFRAME_FIELD_VALUE_AVI_F17_FALSE,
    NV_INFOFRAME_FIELD_VALUE_AVI_F17_TRUE,
    NV_INFOFRAME_FIELD_VALUE_AVI_F17_AUTO = 3,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION {
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_NO_AFD,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_RESERVE01,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_RESERVE02,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_RESERVE03,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_LETTERBOX_GT16x9,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_RESERVE05,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_RESERVE06,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_RESERVE07,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_EQUAL_CODEDFRAME,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_CENTER_4x3,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_CENTER_16x9,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_CENTER_14x9,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_RESERVE12,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_4x3_ON_14x9,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_16x9_ON_14x9,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_16x9_ON_4x3,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOACTIVEPORTION_AUTO = 31,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOCODEDFRAME {
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOCODEDFRAME_NO_DATA,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOCODEDFRAME_4x3,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOCODEDFRAME_16x9,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOCODEDFRAME_FUTURE,
    NV_INFOFRAME_FIELD_VALUE_AVI_ASPECTRATIOCODEDFRAME_AUTO = 7,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_COLORIMETRY {
    NV_INFOFRAME_FIELD_VALUE_AVI_COLORIMETRY_NO_DATA,
    NV_INFOFRAME_FIELD_VALUE_AVI_COLORIMETRY_SMPTE_170M,
    NV_INFOFRAME_FIELD_VALUE_AVI_COLORIMETRY_ITUR_BT709,
    NV_INFOFRAME_FIELD_VALUE_AVI_COLORIMETRY_USE_EXTENDED_COLORIMETRY,
    NV_INFOFRAME_FIELD_VALUE_AVI_COLORIMETRY_AUTO = 7,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_NONUNIFORMPICTURESCALING {
    NV_INFOFRAME_FIELD_VALUE_AVI_NONUNIFORMPICTURESCALING_NO_DATA,
    NV_INFOFRAME_FIELD_VALUE_AVI_NONUNIFORMPICTURESCALING_HORIZONTAL,
    NV_INFOFRAME_FIELD_VALUE_AVI_NONUNIFORMPICTURESCALING_VERTICAL,
    NV_INFOFRAME_FIELD_VALUE_AVI_NONUNIFORMPICTURESCALING_BOTH,
    NV_INFOFRAME_FIELD_VALUE_AVI_NONUNIFORMPICTURESCALING_AUTO = 7,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_RGBQUANTIZATION {
    NV_INFOFRAME_FIELD_VALUE_AVI_RGBQUANTIZATION_DEFAULT,
    NV_INFOFRAME_FIELD_VALUE_AVI_RGBQUANTIZATION_LIMITED_RANGE,
    NV_INFOFRAME_FIELD_VALUE_AVI_RGBQUANTIZATION_FULL_RANGE,
    NV_INFOFRAME_FIELD_VALUE_AVI_RGBQUANTIZATION_RESERVED,
    NV_INFOFRAME_FIELD_VALUE_AVI_RGBQUANTIZATION_AUTO = 7,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_EXTENDEDCOLORIMETRY {
    NV_INFOFRAME_FIELD_VALUE_AVI_EXTENDEDCOLORIMETRY_XVYCC601,
    NV_INFOFRAME_FIELD_VALUE_AVI_EXTENDEDCOLORIMETRY_XVYCC709,
    NV_INFOFRAME_FIELD_VALUE_AVI_EXTENDEDCOLORIMETRY_SYCC601,
    NV_INFOFRAME_FIELD_VALUE_AVI_EXTENDEDCOLORIMETRY_ADOBEYCC601,
    NV_INFOFRAME_FIELD_VALUE_AVI_EXTENDEDCOLORIMETRY_ADOBERGB,
    NV_INFOFRAME_FIELD_VALUE_AVI_EXTENDEDCOLORIMETRY_RESERVED05,
    NV_INFOFRAME_FIELD_VALUE_AVI_EXTENDEDCOLORIMETRY_RESERVED06,
    NV_INFOFRAME_FIELD_VALUE_AVI_EXTENDEDCOLORIMETRY_RESERVED07,
    NV_INFOFRAME_FIELD_VALUE_AVI_EXTENDEDCOLORIMETRY_AUTO = 15,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_ITC {
    NV_INFOFRAME_FIELD_VALUE_AVI_ITC_VIDEO_CONTENT,
    NV_INFOFRAME_FIELD_VALUE_AVI_ITC_ITCONTENT,
    NV_INFOFRAME_FIELD_VALUE_AVI_ITC_AUTO = 3,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION {
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_NONE,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_X02,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_X03,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_X04,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_X05,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_X06,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_X07,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_X08,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_X09,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_X10,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_RESERVED10,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_RESERVED11,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_RESERVED12,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_RESERVED13,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_RESERVED14,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_RESERVED15,
    NV_INFOFRAME_FIELD_VALUE_AVI_PIXELREPETITION_AUTO = 31,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_CONTENTTYPE {
    NV_INFOFRAME_FIELD_VALUE_AVI_CONTENTTYPE_GRAPHICS,
    NV_INFOFRAME_FIELD_VALUE_AVI_CONTENTTYPE_PHOTO,
    NV_INFOFRAME_FIELD_VALUE_AVI_CONTENTTYPE_CINEMA,
    NV_INFOFRAME_FIELD_VALUE_AVI_CONTENTTYPE_GAME,
    NV_INFOFRAME_FIELD_VALUE_AVI_CONTENTTYPE_AUTO = 7,
};

enum NV_INFOFRAME_FIELD_VALUE_AVI_YCCQUANTIZATION {
    NV_INFOFRAME_FIELD_VALUE_AVI_YCCQUANTIZATION_LIMITED_RANGE,
    NV_INFOFRAME_FIELD_VALUE_AVI_YCCQUANTIZATION_FULL_RANGE,
    NV_INFOFRAME_FIELD_VALUE_AVI_YCCQUANTIZATION_RESERVED02,
    NV_INFOFRAME_FIELD_VALUE_AVI_YCCQUANTIZATION_RESERVED03,
    NV_INFOFRAME_FIELD_VALUE_AVI_YCCQUANTIZATION_AUTO = 7,
};

struct NV_INFOFRAME_VIDEO {
    unsigned long vic : 8;  // 0x0
    unsigned long pixelRepeat : 5;  // 0x0
    unsigned long colorSpace : 3;  // 0x0
    unsigned long colorimetry : 3;  // 0x0
    unsigned long extendedColorimetry : 4;  // 0x0
    unsigned long rgbQuantizationRange : 3;  // 0x0
    unsigned long yccQuantizationRange : 3;  // 0x0
    unsigned long itContent : 2;  // 0x0
    unsigned long contentTypes : 3;  // 0x4
    unsigned long scanInfo : 3;  // 0x4
    unsigned long activeFormatInfoPresent : 2;  // 0x4
    unsigned long activeFormatAspectRatio : 5;  // 0x4
    unsigned long picAspectRatio : 3;  // 0x4
    unsigned long nonuniformScaling : 3;  // 0x4
    unsigned long barInfo : 3;  // 0x4
    unsigned long top_bar : 17;  // 0x8
    unsigned long bottom_bar : 17;  // 0xc
    unsigned long left_bar : 17;  // 0x10
    unsigned long right_bar : 17;  // 0x14
    unsigned long Future17 : 2;  // 0x14
    unsigned long Future47 : 2;  // 0x14
};

enum NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELCOUNT {
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELCOUNT_IN_HEADER,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELCOUNT_2,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELCOUNT_3,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELCOUNT_4,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELCOUNT_5,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELCOUNT_6,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELCOUNT_7,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELCOUNT_8,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELCOUNT_AUTO = 15,
};

enum NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE {
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_IN_HEADER,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_PCM,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_AC3,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_MPEG1,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_MP3,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_MPEG2,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_AACLC,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_DTS,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_ATRAC,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_DSD,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_EAC3,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_DTSHD,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_MLP,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_DST,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_WMAPRO,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_USE_CODING_EXTENSION_TYPE,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGTYPE_AUTO = 31,
};

enum NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLESIZE {
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLESIZE_IN_HEADER,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLESIZE_16BITS,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLESIZE_20BITS,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLESIZE_24BITS,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLESIZE_AUTO = 7,
};

enum NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLEFREQUENCY {
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLEFREQUENCY_IN_HEADER,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLEFREQUENCY_32000HZ,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLEFREQUENCY_44100HZ,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLEFREQUENCY_48000HZ,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLEFREQUENCY_88200KHZ,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLEFREQUENCY_96000KHZ,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLEFREQUENCY_176400KHZ,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLEFREQUENCY_192000KHZ,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_SAMPLEFREQUENCY_AUTO = 15,
};

enum NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE {
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_USE_CODING_TYPE,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_HEAAC,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_HEAACV2,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_MPEGSURROUND,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE04,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE05,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE06,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE07,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE08,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE09,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE10,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE11,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE12,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE13,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE14,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE15,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE16,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE17,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE18,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE19,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE20,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE21,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE22,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE23,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE24,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE25,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE26,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE27,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE28,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE29,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE30,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_RESERVE31,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CODINGEXTENSIONTYPE_AUTO = 63,
};

enum NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION {
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_X_X_X_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_X_X_X_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_X_X_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_X_X_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_X_RC_X_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_X_RC_X_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_X_RC_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_X_RC_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_RR_RL_X_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_RR_RL_X_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_X_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_RC_RR_RL_X_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_RC_RR_RL_X_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_RC_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_RC_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_RRC_RLC_RR_RL_X_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_RRC_RLC_RR_RL_X_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_RRC_RLC_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_RRC_RLC_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_X_X_X_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_X_X_X_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_X_X_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_X_X_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_X_RC_X_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_X_RC_X_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_X_RC_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_X_RC_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_RR_RL_X_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_RR_RL_X_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRC_FLC_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_FCH_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_X_FCH_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_TC_X_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_TC_X_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRH_FLH_RR_RL_X_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRH_FLH_RR_RL_X_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRW_FLW_RR_RL_X_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRW_FLW_RR_RL_X_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_TC_RC_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_TC_RC_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FCH_RC_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FCH_RC_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_TC_FCH_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_TC_FCH_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRH_FLH_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRH_FLH_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRW_FLW_RR_RL_FC_X_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_FRW_FLW_RR_RL_FC_LFE_FR_FL,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_CHANNELALLOCATION_AUTO = 511,
};

enum NV_INFOFRAME_FIELD_VALUE_AUDIO_LFEPLAYBACKLEVEL {
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LFEPLAYBACKLEVEL_NO_DATA,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LFEPLAYBACKLEVEL_0DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LFEPLAYBACKLEVEL_PLUS10DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LFEPLAYBACKLEVEL_RESERVED03,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LFEPLAYBACKLEVEL_AUTO = 7,
};

enum NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES {
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_0DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_1DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_2DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_3DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_4DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_5DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_6DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_7DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_8DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_9DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_10DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_11DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_12DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_13DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_14DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_15DB,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_LEVELSHIFTVALUES_AUTO = 31,
};

enum NV_INFOFRAME_FIELD_VALUE_AUDIO_DOWNMIX {
    NV_INFOFRAME_FIELD_VALUE_AUDIO_DOWNMIX_PERMITTED,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_DOWNMIX_PROHIBITED,
    NV_INFOFRAME_FIELD_VALUE_AUDIO_DOWNMIX_AUTO = 3,
};

struct NV_INFOFRAME_AUDIO {
    unsigned long codingType : 5;  // 0x0
    unsigned long codingExtensionType : 6;  // 0x0
    unsigned long sampleSize : 3;  // 0x0
    unsigned long sampleRate : 4;  // 0x0
    unsigned long channelCount : 4;  // 0x0
    unsigned long speakerPlacement : 9;  // 0x0
    unsigned long downmixInhibit : 2;  // 0x4
    unsigned long lfePlaybackLevel : 3;  // 0x4
    unsigned long levelShift : 5;  // 0x4
    unsigned long Future12 : 2;  // 0x4
    unsigned long Future2x : 4;  // 0x4
    unsigned long Future3x : 4;  // 0x4
    unsigned long Future52 : 2;  // 0x4
    unsigned long Future6 : 9;  // 0x4
    unsigned long Future7 : 9;  // 0x8
    unsigned long Future8 : 9;  // 0x8
    unsigned long Future9 : 9;  // 0x8
    unsigned long Future10 : 9;  // 0xc
};

struct NV_INFOFRAME_DATA {
    unsigned long version;  // 0x0
    unsigned short size;  // 0x4
    unsigned char cmd;  // 0x6
    unsigned char type;  // 0x7
    union {
        NV_INFOFRAME_PROPERTY property;
        NV_INFOFRAME_AUDIO audio;
        NV_INFOFRAME_VIDEO video;
    } infoframe;
};

enum NV_COLOR_CMD {
    NV_COLOR_CMD_GET = 1,
    NV_COLOR_CMD_SET,
    NV_COLOR_CMD_IS_SUPPORTED_COLOR,
    NV_COLOR_CMD_GET_DEFAULT,
};

enum NV_COLOR_FORMAT {
    NV_COLOR_FORMAT_RGB,
    NV_COLOR_FORMAT_YUV422,
    NV_COLOR_FORMAT_YUV444,
    NV_COLOR_FORMAT_DEFAULT = 254,
    NV_COLOR_FORMAT_AUTO,
};

enum NV_COLOR_COLORIMETRY {
    NV_COLOR_COLORIMETRY_RGB,
    NV_COLOR_COLORIMETRY_YCC601,
    NV_COLOR_COLORIMETRY_YCC709,
    NV_COLOR_COLORIMETRY_XVYCC601,
    NV_COLOR_COLORIMETRY_XVYCC709,
    NV_COLOR_COLORIMETRY_SYCC601,
    NV_COLOR_COLORIMETRY_ADOBEYCC601,
    NV_COLOR_COLORIMETRY_ADOBERGB,
    NV_COLOR_COLORIMETRY_BT2020RGB,
    NV_COLOR_COLORIMETRY_BT2020YCC,
    NV_COLOR_COLORIMETRY_BT2020cYCC,
    NV_COLOR_COLORIMETRY_DEFAULT = 254,
    NV_COLOR_COLORIMETRY_AUTO,
};

enum _NV_DYNAMIC_RANGE {
    NV_DYNAMIC_RANGE_VESA,
    NV_DYNAMIC_RANGE_CEA,
    NV_DYNAMIC_RANGE_AUTO = 255,
};

enum _NV_BPC {
    NV_BPC_DEFAULT,
    NV_BPC_6,
    NV_BPC_8,
    NV_BPC_10,
    NV_BPC_12,
    NV_BPC_16,
};

struct _NV_COLOR_DATA_V1 {
    unsigned long version;  // 0x0
    unsigned short size;  // 0x4
    unsigned char cmd;  // 0x6
    struct {
        unsigned char colorFormat;
        unsigned char colorimetry;
    } data;
};

struct _NV_COLOR_DATA_V2 {
    unsigned long version;  // 0x0
    unsigned short size;  // 0x4
    unsigned char cmd;  // 0x6
    struct {
        unsigned char colorFormat;
        unsigned char colorimetry;
        unsigned char dynamicRange;
    } data;
};

struct _NV_COLOR_DATA_V3 {
    unsigned long version;  // 0x0
    unsigned short size;  // 0x4
    unsigned char cmd;  // 0x6
    struct {
        unsigned char colorFormat;
        unsigned char colorimetry;
        unsigned char dynamicRange;
        _NV_BPC bpc;
    } data;
};

enum NV_VIRTUALMODE_CMD {
    NV_VIRTUALMODE_CMD_GET_INFO = 1,
};

struct NV_VIRTUALMODE_INFO {
    unsigned long isCapableOfVirtualMode : 1;  // 0x0
    unsigned long isInVirtualMode : 1;  // 0x0
    unsigned long reserved : 30;  // 0x0
};

struct NV_VIRTUALMODE_DATA {
    unsigned long version;  // 0x0
    NV_VIRTUALMODE_CMD cmd;  // 0x4
    union {
        NV_VIRTUALMODE_INFO virtualModeInfo;
    } data;
};

struct _NV_DISPLAY_MODE_INFO {
    unsigned long version;  // 0x0
    unsigned long width;  // 0x4
    unsigned long height;  // 0x8
    unsigned long depth;  // 0xc
    unsigned long refreshRate1K;  // 0x10
    unsigned long preferred : 1;  // 0x14
    unsigned long reserved : 31;  // 0x14
};

struct NV_DISPLAY_DVC_INFO {
    unsigned long version;  // 0x0
    unsigned long currentLevel;  // 0x4
    unsigned long minLevel;  // 0x8
    unsigned long maxLevel;  // 0xc
};

struct NV_DISPLAY_DVC_INFO_EX {
    unsigned long version;  // 0x0
    int currentLevel;  // 0x4
    int minLevel;  // 0x8
    int maxLevel;  // 0xc
    int defaultLevel;  // 0x10
};

struct NV_DISPLAY_HUE_INFO {
    unsigned long version;  // 0x0
    unsigned long currentHueAngle;  // 0x4
    unsigned long defaultHueAngle;  // 0x8
};

struct NV_DISPLAY_IMAGE_SHARPENING_INFO {
    unsigned long version;  // 0x0
    unsigned long currentLevel;  // 0x4
    unsigned long minLevel;  // 0x8
    unsigned long maxLevel;  // 0xc
};

struct NV_TV_ENCODER_CONTROLS {
    unsigned long version;  // 0x0
    struct {
        unsigned long defaultLevel;
        unsigned long currentLevel;
        unsigned long minLevel;
        unsigned long maxLevel;
    } flicker;
    struct {
        unsigned long defaultLevel;
        unsigned long currentLevel;
        unsigned long minLevel;
        unsigned long maxLevel;
    } saturation;
};

enum NV_TV_BORDER_COLOR {
    NV_TV_BORDER_COLOR_BLACK,
    NV_TV_BORDER_COLOR_GREY,
};

struct NV_TIMING_FLAG {
    unsigned long isInterlaced : 4;  // 0x0
    unsigned long reserved0 : 12;  // 0x0
    unsigned long tvFormat : 8;  // 0x4
    unsigned long ceaId : 8;  // 0x4
    unsigned long nvPsfId : 8;  // 0x4
    unsigned long scaling : 8;  // 0x8
};

struct _NV_TIMING_INPUT {
    unsigned long version;  // 0x0
    unsigned long width;  // 0x4
    unsigned long height;  // 0x8
    float rr;  // 0xc
    NV_TIMING_FLAG flag;  // 0x10
    _NV_TIMING_OVERRIDE type;  // 0x1c
};

enum NV_MONITOR_CAPS_TYPE {
    NV_MONITOR_CAPS_TYPE_HDMI_VSDB = 0x1000,
    NV_MONITOR_CAPS_TYPE_HDMI_VCDB,
};

struct _NV_MONITOR_CAPS_VCDB {
    unsigned char quantizationRangeYcc : 1;  // 0x0
    unsigned char quantizationRangeRgb : 1;  // 0x0
    unsigned char scanInfoPreferredVideoFormat : 2;  // 0x0
    unsigned char scanInfoITVideoFormats : 2;  // 0x0
    unsigned char scanInfoCEVideoFormats : 2;  // 0x0
};

struct _NV_MONITOR_CAPS_VSDB {
    unsigned char sourcePhysicalAddressB : 4;  // 0x0
    unsigned char sourcePhysicalAddressA : 4;  // 0x0
    unsigned char sourcePhysicalAddressD : 4;  // 0x1
    unsigned char sourcePhysicalAddressC : 4;  // 0x1
    unsigned char supportDualDviOperation : 1;  // 0x2
    unsigned char reserved6 : 2;  // 0x2
    unsigned char supportDeepColorYCbCr444 : 1;  // 0x2
    unsigned char supportDeepColor30bits : 1;  // 0x2
    unsigned char supportDeepColor36bits : 1;  // 0x2
    unsigned char supportDeepColor48bits : 1;  // 0x2
    unsigned char supportAI : 1;  // 0x2
    unsigned char maxTmdsClock;  // 0x3
    unsigned char cnc0SupportGraphicsTextContent : 1;  // 0x4
    unsigned char cnc1SupportPhotoContent : 1;  // 0x4
    unsigned char cnc2SupportCinemaContent : 1;  // 0x4
    unsigned char cnc3SupportGameContent : 1;  // 0x4
    unsigned char reserved8 : 1;  // 0x4
    unsigned char hasVicEntries : 1;  // 0x4
    unsigned char hasInterlacedLatencyField : 1;  // 0x4
    unsigned char hasLatencyField : 1;  // 0x4
    unsigned char videoLatency;  // 0x5
    unsigned char audioLatency;  // 0x6
    unsigned char interlacedVideoLatency;  // 0x7
    unsigned char interlacedAudioLatency;  // 0x8
    unsigned char reserved13 : 7;  // 0x9
    unsigned char has3dEntries : 1;  // 0x9
    unsigned char hdmi3dLength : 5;  // 0xa
    unsigned char hdmiVicLength : 3;  // 0xa
    unsigned char hdmi_vic[7];  // 0xb
    unsigned char hdmi_3d[31];  // 0x12
};

struct _NV_MONITOR_CAPABILITIES_V1 {
    unsigned long version;  // 0x0
    unsigned short size;  // 0x4
    unsigned long infoType;  // 0x8
    unsigned long connectorType;  // 0xc
    unsigned char bIsValidInfo : 1;  // 0x10
    union {
        _NV_MONITOR_CAPS_VSDB vsdb;
        _NV_MONITOR_CAPS_VCDB vcdb;
    } data;
};

struct _NV_MONITOR_COLOR_DATA {
    unsigned long version;  // 0x0
    _NV_DP_COLOR_FORMAT colorFormat;  // 0x4
    _NV_DP_BPC backendBitDepths;  // 0x8
};

struct NV_CUSTOM_DISPLAY {
    unsigned long version;  // 0x0
    unsigned long width;  // 0x4
    unsigned long height;  // 0x8
    unsigned long depth;  // 0xc
    _NV_FORMAT colorFormat;  // 0x10
    NV_VIEWPORTF srcPartition;  // 0x14
    float xRatio;  // 0x24
    float yRatio;  // 0x28
    _NV_TIMING timing;  // 0x2c
    unsigned long hwModeSetOnly : 1;  // 0x8c
};

struct NV_UNDERSCAN_CAP {
    unsigned long version;  // 0x0
    float xRatioMin;  // 0x4
    float xRatioMax;  // 0x8
    float yRatioMin;  // 0xc
    float yRatioMax;  // 0x10
    unsigned long supportSourceUnderscan : 1;  // 0x14
    unsigned long supportScalerUnderscan : 1;  // 0x14
    unsigned long supportMonitorIdMatch : 1;  // 0x14
    unsigned long supportDisplayOutputIdMatch : 1;  // 0x14
    unsigned long supportXYIndependentCtrl : 1;  // 0x14
    unsigned long isSourceUnderscanRecommended : 1;  // 0x14
    unsigned long isScalerUnderscanRecommended : 1;  // 0x14
};

struct NV_UNDERSCAN_CONFIG {
    unsigned long version;  // 0x0
    float xRatio;  // 0x4
    float yRatio;  // 0x8
    unsigned long nativeWidth;  // 0xc
    unsigned long nativeHeight;  // 0x10
    unsigned long nativeRR;  // 0x14
    unsigned long isInterlaced : 1;  // 0x18
    unsigned long isScalerUnderscan : 1;  // 0x18
    unsigned long isOnThisMonitorOnly : 1;  // 0x18
    unsigned long isOnThisDisplayOutputIdOnly : 1;  // 0x18
    unsigned long isEnabled : 1;  // 0x18
    unsigned long reserved : 27;  // 0x18
};

struct _NV_DISPLAY_FEATURE {
    unsigned long enableScalerUnderscan : 1;  // 0x0
    unsigned long enableCEoverHDMI : 1;  // 0x0
    unsigned long reservedOEM : 1;  // 0x0
    unsigned long isDriverCtrlCEoverHDMI : 1;  // 0x0
    unsigned long reserved : 28;  // 0x0
};

enum _NV_DPCD_CMD {
    NV_DP_AUXCH_CMD_REQ_TYPE_WRITE,
    NV_DP_AUXCH_CMD_REQ_TYPE_READ,
    NV_DP_AUXCH_CMD_REQ_TYPE_I2C_WRITE,
    NV_DP_AUXCH_CMD_REQ_TYPE_I2C_READ,
    NV_DP_AUXCH_CMD_REQ_TYPE_I2C_WRITE_STATUS,
    NV_DP_AUXCH_CMD_REQ_TYPE_MOT_I2C_WRITE,
    NV_DP_AUXCH_CMD_REQ_TYPE_MOT_I2C_READ,
};

enum _NV_DPCD_REPLY_TYPE {
    NV_DP_AUXCH_REPLYTYPE_ACK,
    NV_DP_AUXCH_REPLYTYPE_NACK,
    NV_DP_AUXCH_REPLYTYPE_DEFER,
    NV_DP_AUXCH_REPLYTYPE_TIMEOUT = 255,
    NV_DP_AUXCH_REPLYTYPE_INVALID_ARGUMENT = -1,
};

struct _NV_DPCD_PARAMS_V1 {
    unsigned long version;  // 0x0
    unsigned long displayId;  // 0x4
    _NV_DPCD_CMD cmd;  // 0x8
    unsigned long addr;  // 0xc
    unsigned char data[16];  // 0x10
    unsigned long size;  // 0x20
    _NV_DPCD_REPLY_TYPE replyType;  // 0x24
};

struct _NV_DPCD_PARAMS_V2 {
    unsigned long version;  // 0x0
    unsigned long displayId;  // 0x4
    _NV_DPCD_CMD cmd;  // 0x8
    unsigned long addr;  // 0xc
    unsigned char data[16];  // 0x10
    unsigned long size;  // 0x20
    _NV_DPCD_REPLY_TYPE replyType;  // 0x24
    _NV_DP_ADDRESS auxAddress;  // 0x28
};

enum _NV_HYBRID_MODE {
    NV_HYBRID_MODE_IGPU,
    NV_HYBRID_MODE_DGPU,
    NV_HYBRID_MODE_MULTI_ADAPTER,
    NV_HYBRID_MODE_INVALID,
    NV_HYBRID_MODE_DGPU_WARMUP,
    NV_HYBRID_MODE_DGPU_DEEP_IDLE,
    NV_HYBRID_MODE_INSTALL,
    NV_HYBRID_MODE_ADAPTIVE,
};

enum _NV_HYBRID_SWITCH_METHOD {
    NV_HYBRID_SWITCH_METHOD_NONE,
    NV_HYBRID_SWITCH_METHOD_UNKNOWN,
    NV_HYBRID_SWITCH_METHOD_HOTKEY,
    NV_HYBRID_SWITCH_METHOD_PHYSICAL_SWITCH,
};

struct NV_HYBRID_TRANSITION_METHOD {
    _NV_HYBRID_SWITCH_METHOD method;  // 0x0
    unsigned long numberOfWays;  // 0x4
};

enum _NV_COPROC_STATUS {
    NV_COPROC_STATUS_OK,
    NV_COPROC_STATUS_CHIPSET_NOT_SUPPORTED,
    NV_COPROC_STATUS_MGPU_NOT_SUPPORTED,
    NV_COPROC_STATUS_DGPU_NOT_SUPPORTED = 4,
    NV_COPROC_STATUS_INVALID_GPU_COUNT = 8,
    NV_COPROC_STATUS_DISABLED_BY_REG_KEY = 16,
    NV_COPROC_STATUS_DGPU_POSTING_DEVICE = 32,
    NV_COPROC_STATUS_DISABLED_BY_HYBRID = 64,
    NV_COPROC_STATUS_OS_NOT_SUPPORTED = 128,
    NV_COPROC_STATUS_SBIOS_NOT_CONFIGURED = 256,
    NV_COPROC_STATUS_DGPU_NOT_SUPPORTED_BY_MSHYBRID = 512,
    NV_COPROC_STATUS_TRANSCODE_ONLY_NOT_SUPPORTED = 0x400,
    NV_COPROC_STATUS_XGPU_NOT_SUPPORTED = 0x800,
    NV_COPROC_STATUS_DISABLED_NOT_SUPPORTED_IGPU_DRIVER_MODEL = 0x1000,
    NV_COPROC_STATUS_UNKNOWN = -1,
};

enum _NV_COPROC_PROBLEM_TYPE {
    NV_COPROC_PROBLEM_MISC = 1,
    NV_COPROC_PROBLEM_DISABLED,
    NV_COPROC_PROBLEM_DDI_ACQUIRE = 4,
    NV_COPROC_PROBLEM_BUS_SCAN = 8,
    NV_COPROC_PROBLEM_POWER_EVENT = 16,
    NV_COPROC_PROBLEM_PS_RULE = 32,
    NV_COPROC_PROBLEM_ACPI = 64,
    NV_COPROC_PROBLEM_DEVICE = 128,
    NV_COPROC_PROBLEM_OUTSTANDING_LOCK = 256,
    NV_COPROC_PROBLEM_CPUVISIBLE_SURFACE = 512,
    NV_COPROC_PROBLEM_SRLESS_MONITOR = 0x400,
    NV_COPROC_PROBLEM_AUDIO_MONITOR = 0x800,
    NV_COPROC_PROBLEM_FLIP = 0x1000,
    NV_COPROC_PROBLEM_CMD_BUF = 0x2000,
    NV_COPROC_PROBLEM_DEFERRED_WORK = 0x4000,
    NV_COPROC_PROBLEM_SR_INACTIVE = 0x8000,
    NV_COPROC_PROBLEM_REF_RM = 0x10000,
    NV_COPROC_PROBLEM_REF_MSHYBRID = 0x20000,
};

enum _NV_COPROC_STATE {
    NV_COPROC_STATE_DGPU_GOLD,
    NV_COPROC_STATE_DGPU_ON,
    NV_COPROC_STATE_DGPU_GC6,
};

enum _NV_JT_FLAGS {
    NV_JT_FLAGS_NONE,
    NV_JT_FLAGS_GC6_ENABLED,
    NV_JT_FLAGS_SUPPORTS_GC6_TDR,
};

struct NV_COPROC_FLAGS_EX {
    unsigned long version;  // 0x0
    unsigned long is_IGPU_MODE_ONLY : 1;  // 0x4
    unsigned long is_DGPU_MODE_ONLY : 1;  // 0x4
    unsigned long reserved : 30;  // 0x4
};

enum _NVAPI_COPROC_OVERRIDE_OPTION {
    NVAPI_COPROC_OVERRIDE_OPTION_SET,
    NVAPI_COPROC_OVERRIDE_OPTION_RESET,
};

struct _NV_COPROC_OVERRIDE_INFO_FLAGS {
    unsigned long version;  // 0x0
    _NVAPI_COPROC_OVERRIDE_OPTION coprocOverrideOption;  // 0x4
    unsigned long is_STOP_WHITELISTING_APP_FOR_DGPU : 1;  // 0x8
    unsigned long reserved : 31;  // 0x8
};

enum NV_COPROC_POWER_OFF_MODE {
    NV_COPROC_POWER_OFF_MODE_UNSAFE,
    NV_COPROC_POWER_OFF_MODE_GPU_OFF,
    NV_COPROC_POWER_OFF_MODE_HDA_REMOVE = 0xff10,
};

struct NV_COPROC_APP_INFO {
    unsigned long version;  // 0x0
    unsigned long appStatus;  // 0x4
};

enum NV_COPROC_APP_STATUS {
    NV_COPROC_APP_STATUS_ENABLED,
    NV_COPROC_APP_STATUS_DISABLED,
};

struct NV_HYBRID_APP_INFO {
    unsigned long version;  // 0x0
    char appName[256];  // 0x4
    char friendlyName[256];  // 0x104
};

struct _NV_PIVOT_V1 {
    unsigned long version;  // 0x0
    _NV_TIMING timing;  // 0x4
    _NV_DP_COLOR_FORMAT colorFormat;  // 0x64
    _NV_DP_BPC backendBitDepth;  // 0x68
};

enum _NV_CLUSTER_TYPE {
    NV_CLUSTER_TYPE_UNKNOWN,
    NV_CLUSTER_TYPE_DP_STREAM_CLONE,
};

enum _NV_CLUSTER_STATE {
    NV_CLUSTER_STATE_UNKNOWN,
    NV_CLUSTER_STATE_DISABLED,
    NV_CLUSTER_STATE_ENABLED,
    NV_CLUSTER_STATE_DELETE,
};

enum _NV_CLUSTER_DISCOVERY_MODE {
    NV_CLUSTER_DISCOVERY_MODE_UNKNOWN,
    NV_CLUSTER_DISCOVERY_MODE_MANUAL,
    NV_CLUSTER_DISCOVERY_MODE_AUTO,
};

struct _NV_CLUSTER_V1 {
    unsigned long version;  // 0x0
    unsigned long id;  // 0x4
    unsigned long displayId;  // 0x8
    unsigned long priority;  // 0xc
    _NV_PIVOT_V1 pivot;  // 0x10
    _NV_CLUSTER_TYPE type;  // 0x7c
    _NV_CLUSTER_DISCOVERY_MODE discoveryMode;  // 0x80
    _NV_CLUSTER_STATE state;  // 0x84
    unsigned long numOfNodeEntries;  // 0x88
    _NV_DP_NODE_INFO * pDPNodeEntries;  // 0x90
    unsigned long isCEDevice : 1;  // 0x98
    unsigned long isAudioCapable : 1;  // 0x98
    unsigned long reserved : 30;  // 0x98
};

struct NV_DISPLAY_REFRESH_RATE {
    unsigned long numerator;  // 0x0
    unsigned long denominator;  // 0x4
};

struct NV_DISPLAY_TARGET_ORIGIN {
    unsigned long gvo : 1;  // 0x0
    unsigned long sdtv : 1;  // 0x0
    unsigned long lenovoSlowRefreshRate : 1;  // 0x0
    unsigned long virtualMode : 1;  // 0x0
    unsigned long hybridList : 1;  // 0x0
    unsigned long nbsi : 1;  // 0x0
    unsigned long infStandard : 1;  // 0x0
    unsigned long infCustom : 1;  // 0x0
    unsigned long hdtv : 1;  // 0x0
    unsigned long fallbackNvmode : 1;  // 0x0
    unsigned long fallbackHdtv : 1;  // 0x0
    unsigned long underscan : 1;  // 0x0
    unsigned long custom : 1;  // 0x0
    unsigned long osAdditionalMode : 1;  // 0x0
    unsigned long nativeRotation : 1;  // 0x0
    unsigned long hSpan : 1;  // 0x0
    unsigned long vSpan : 1;  // 0x0
    unsigned long edid : 1;  // 0x0
    unsigned long edidNativeRefreshRate : 1;  // 0x0
    unsigned long edidDTD : 1;  // 0x0
    unsigned long edidSTD : 1;  // 0x0
    unsigned long edidEST : 1;  // 0x0
    unsigned long edidCVT : 1;  // 0x0
    unsigned long edid861ST : 1;  // 0x0
    unsigned long edidExtDTD : 1;  // 0x0
    unsigned long edidExtVTB : 1;  // 0x0
    unsigned long edidHdmiExt : 1;  // 0x0
    unsigned long reserved : 5;  // 0x0
};

struct NV_BACKEND_TIMING_INFO_V1 {
    unsigned long version;  // 0x0
    NV_DISPLAY_TARGET_ORIGIN targetOrigin;  // 0x4
    _NV_TIMING timingInfo;  // 0x8
};

struct _NV_DISPLAY_BLANKING_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned long blankingState : 1;  // 0x4
    unsigned long persistBlankingAcrossHotPlugUnplug : 1;  // 0x4
    unsigned long reserved : 30;  // 0x4
};

struct NV_DISPLAY_SETTING {
    unsigned long width;  // 0x0
    unsigned long height;  // 0x4
    _NV_FORMAT colorFormat;  // 0x8
    NV_DISPLAY_REFRESH_RATE refreshRate;  // 0xc
    unsigned long reserved;  // 0x14
};

struct NV_HCLONE_PATH_V1 {
    unsigned long version;  // 0x0
    unsigned long isNonNVIDIA : 1;  // 0x4
    unsigned long isAttachedToDesktop : 1;  // 0x4
    unsigned long reserved : 30;  // 0x4
    unsigned long sourceId;  // 0x8
    union {
        unsigned long targetId;  // 0xc
        unsigned long displayId;  // 0xc
    };
    NV_DISPLAY_SETTING dispSetting;  // 0x10
    unsigned long reserved1;  // 0x28
};

struct NV_HCLONE_NODE_V1 {
    unsigned long version;  // 0x0
    unsigned long numPaths;  // 0x4
    NV_HCLONE_PATH_V1 * pHClonePathArray;  // 0x8
    unsigned long reserved1;  // 0x10
};

enum NV_HCLONE_HOTPLUG_BEHAVIOR {
    NV_HCLONE_HOTPLUG_BEHAVIOR_CCD,
    NV_HCLONE_HOTPLUG_BEHAVIOR_EXTENDED,
    NV_HCLONE_HOTPLUG_BEHAVIOR_UI,
};

struct NV_HCLONE_TOPOLOGY_V1 {
    unsigned long version;  // 0x0
    unsigned long numHCloneNodes;  // 0x4
    NV_HCLONE_NODE_V1 * pHCloneNodeArray;  // 0x8
    unsigned long isMultiHClonePairsEnabled : 1;  // 0x10
    unsigned long isNWayHCloneNodesEnabled : 1;  // 0x10
    unsigned long reserved1 : 30;  // 0x10
    NV_HCLONE_HOTPLUG_BEHAVIOR HCloneHotPlugBehavior;  // 0x14
};

enum _NV_RESOLUTION_SPEC {
    NV_RESOLUTION_SPEC_UNKNOWN,
    NV_RESOLUTION_SPEC_VESA,
    NV_RESOLUTION_SPEC_CEA,
    NV_RESOLUTION_SPEC_HANDHELD,
};

struct _NV_RESOLUTION_EX_V1 {
    unsigned long version;  // 0x0
    unsigned long width;  // 0x4
    unsigned long height;  // 0x8
    unsigned long colorDepth;  // 0xc
    unsigned long refreshRate;  // 0x10
    unsigned short isInterlaced : 1;  // 0x14
    unsigned short isNative : 1;  // 0x14
    unsigned short is3D : 1;  // 0x14
    unsigned short reserved : 13;  // 0x14
    _NV_RESOLUTION_SPEC originSpec;  // 0x18
};

enum _NV_VRR_MODE {
    NV_VRR_MODE_NOT_SUPPORTED,
    NV_VRR_MODE_FULLSCREEN_ONLY,
    NV_VRR_MODE_FULLSCREEN_AND_WINDOWED,
};

struct _NV_VRR_SETTINGS {
    unsigned long version;  // 0x0
    _NV_VRR_MODE currentSupportedMode;  // 0x4
    unsigned long problemFlags;  // 0x8
};

struct _NV_DIRECT_MODE_DISPLAY_HANDLE {
    unsigned long displayId;  // 0x0
    void * pDisplayContext;  // 0x8
};

enum _NV_ENUM_DIRECTMODE_DISPLAY_FLAG {
    NV_ENUM_DIRECTMODE_DISPLAY_CAPABLE,
    NV_ENUM_DIRECTMODE_DISPLAY_ENABLED,
};

enum _NV_DIRECTMODE_DISPLAY_CONTROL {
    NV_DM_DISPLAY_CONTROL_POWER_ON,
    NV_DM_DISPLAY_CONTROL_POWER_OFF,
    NV_DM_DISPLAY_CONTROL_VISIBILITY_ON,
    NV_DM_DISPLAY_CONTROL_VISIBILITY_OFF,
};

struct NvNotifyHandle__ {
    int unused;  // 0x0
};

struct NV_MOSAIC_TOPO_DETAILS {
    unsigned long version;  // 0x0
    NvLogicalGpuHandle__ * hLogicalGPU;  // 0x8
    unsigned long validityMask;  // 0x10
    unsigned long rowCount;  // 0x14
    unsigned long colCount;  // 0x18
    struct {
        unsigned long displayOutputId;
        long overlapX;
        long overlapY;
    } gpuLayout[8][8];  // 0x20
};

enum NV_MOSAIC_TOPO_TYPE {
    NV_MOSAIC_TOPO_TYPE_ALL,
    NV_MOSAIC_TOPO_TYPE_BASIC,
    NV_MOSAIC_TOPO_TYPE_PASSIVE_STEREO,
    NV_MOSAIC_TOPO_TYPE_SCALED_CLONE,
    NV_MOSAIC_TOPO_TYPE_PASSIVE_STEREO_SCALED_CLONE,
    NV_MOSAIC_TOPO_TYPE_MAX,
};

enum NV_MOSAIC_TOPO {
    NV_MOSAIC_TOPO_NONE,
    NV_MOSAIC_TOPO_BEGIN_BASIC,
    NV_MOSAIC_TOPO_1x2_BASIC = 1,
    NV_MOSAIC_TOPO_2x1_BASIC,
    NV_MOSAIC_TOPO_1x3_BASIC,
    NV_MOSAIC_TOPO_3x1_BASIC,
    NV_MOSAIC_TOPO_1x4_BASIC,
    NV_MOSAIC_TOPO_4x1_BASIC,
    NV_MOSAIC_TOPO_2x2_BASIC,
    NV_MOSAIC_TOPO_2x3_BASIC,
    NV_MOSAIC_TOPO_2x4_BASIC,
    NV_MOSAIC_TOPO_3x2_BASIC,
    NV_MOSAIC_TOPO_4x2_BASIC,
    NV_MOSAIC_TOPO_1x5_BASIC,
    NV_MOSAIC_TOPO_1x6_BASIC,
    NV_MOSAIC_TOPO_7x1_BASIC,
    NV_MOSAIC_TOPO_END_BASIC = 23,
    NV_MOSAIC_TOPO_BEGIN_PASSIVE_STEREO,
    NV_MOSAIC_TOPO_1x2_PASSIVE_STEREO = 24,
    NV_MOSAIC_TOPO_2x1_PASSIVE_STEREO,
    NV_MOSAIC_TOPO_1x3_PASSIVE_STEREO,
    NV_MOSAIC_TOPO_3x1_PASSIVE_STEREO,
    NV_MOSAIC_TOPO_1x4_PASSIVE_STEREO,
    NV_MOSAIC_TOPO_4x1_PASSIVE_STEREO,
    NV_MOSAIC_TOPO_2x2_PASSIVE_STEREO,
    NV_MOSAIC_TOPO_END_PASSIVE_STEREO = 34,
    NV_MOSAIC_TOPO_MAX,
};

struct NV_MOSAIC_TOPO_BRIEF {
    unsigned long version;  // 0x0
    NV_MOSAIC_TOPO topo;  // 0x4
    unsigned long enabled;  // 0x8
    unsigned long isPossible;  // 0xc
};

struct _NV_MOSAIC_DISPLAY_SETTING_V1 {
    unsigned long version;  // 0x0
    unsigned long width;  // 0x4
    unsigned long height;  // 0x8
    unsigned long bpp;  // 0xc
    unsigned long freq;  // 0x10
};

struct NV_MOSAIC_DISPLAY_SETTING_V2 {
    unsigned long version;  // 0x0
    unsigned long width;  // 0x4
    unsigned long height;  // 0x8
    unsigned long bpp;  // 0xc
    unsigned long freq;  // 0x10
    unsigned long rrx1k;  // 0x14
};

struct _NV_MOSAIC_SUPPORTED_TOPO_INFO_V1 {
    unsigned long version;  // 0x0
    unsigned long topoBriefsCount;  // 0x4
    NV_MOSAIC_TOPO_BRIEF topoBriefs[35];  // 0x8
    unsigned long displaySettingsCount;  // 0x238
    _NV_MOSAIC_DISPLAY_SETTING_V1 displaySettings[40];  // 0x23c
};

struct _NV_MOSAIC_SUPPORTED_TOPO_INFO_V2 {
    unsigned long version;  // 0x0
    unsigned long topoBriefsCount;  // 0x4
    NV_MOSAIC_TOPO_BRIEF topoBriefs[35];  // 0x8
    unsigned long displaySettingsCount;  // 0x238
    NV_MOSAIC_DISPLAY_SETTING_V2 displaySettings[40];  // 0x23c
};

struct NV_MOSAIC_TOPO_GROUP {
    unsigned long version;  // 0x0
    NV_MOSAIC_TOPO_BRIEF brief;  // 0x4
    unsigned long count;  // 0x14
    NV_MOSAIC_TOPO_DETAILS topos[2];  // 0x18
};

struct _NV_MOSAIC_GRID_TOPO_DISPLAY_V1 {
    unsigned long displayId;  // 0x0
    int overlapX;  // 0x4
    int overlapY;  // 0x8
    _NV_ROTATE rotation;  // 0xc
    unsigned long cloneGroup;  // 0x10
};

enum _NV_PIXEL_SHIFT_TYPE {
    NV_PIXEL_SHIFT_TYPE_NO_PIXEL_SHIFT,
    NV_PIXEL_SHIFT_TYPE_2x2_TOP_LEFT_PIXELS,
    NV_PIXEL_SHIFT_TYPE_2x2_BOTTOM_RIGHT_PIXELS,
};

struct _NV_MOSAIC_GRID_TOPO_DISPLAY_V2 {
    unsigned long version;  // 0x0
    unsigned long displayId;  // 0x4
    int overlapX;  // 0x8
    int overlapY;  // 0xc
    _NV_ROTATE rotation;  // 0x10
    unsigned long cloneGroup;  // 0x14
    _NV_PIXEL_SHIFT_TYPE pixelShiftType;  // 0x18
};

struct _NV_MOSAIC_GRID_TOPO_V1 {
    unsigned long version;  // 0x0
    unsigned long rows;  // 0x4
    unsigned long columns;  // 0x8
    unsigned long displayCount;  // 0xc
    unsigned long applyWithBezelCorrect : 1;  // 0x10
    unsigned long immersiveGaming : 1;  // 0x10
    unsigned long baseMosaic : 1;  // 0x10
    unsigned long driverReloadAllowed : 1;  // 0x10
    unsigned long acceleratePrimaryDisplay : 1;  // 0x10
    unsigned long reserved : 27;  // 0x10
    _NV_MOSAIC_GRID_TOPO_DISPLAY_V1 displays[64];  // 0x14
    _NV_MOSAIC_DISPLAY_SETTING_V1 displaySettings;  // 0x514
};

struct _NV_MOSAIC_GRID_TOPO_V2 {
    unsigned long version;  // 0x0
    unsigned long rows;  // 0x4
    unsigned long columns;  // 0x8
    unsigned long displayCount;  // 0xc
    unsigned long applyWithBezelCorrect : 1;  // 0x10
    unsigned long immersiveGaming : 1;  // 0x10
    unsigned long baseMosaic : 1;  // 0x10
    unsigned long driverReloadAllowed : 1;  // 0x10
    unsigned long acceleratePrimaryDisplay : 1;  // 0x10
    unsigned long pixelShift : 1;  // 0x10
    unsigned long reserved : 26;  // 0x10
    _NV_MOSAIC_GRID_TOPO_DISPLAY_V2 displays[64];  // 0x14
    _NV_MOSAIC_DISPLAY_SETTING_V1 displaySettings;  // 0x714
};

struct NV_MOSAIC_CAPS_V1 {
    unsigned long version;  // 0x0
    unsigned long bSupportsImmersiveGaming : 1;  // 0x4
    unsigned long bSupportsMosaicSli : 1;  // 0x4
    unsigned long bSupportsGlobalRotation : 1;  // 0x4
    unsigned long bSupportsPerDisplayRotation : 1;  // 0x4
    unsigned long bSupportsPerDisplaySettings : 1;  // 0x4
    unsigned long bSupportsOverlap : 1;  // 0x4
    unsigned long bSupportsGaps : 1;  // 0x4
    unsigned long bSupportsUnevenGapping : 1;  // 0x4
    unsigned long bSupportsBaseMosaic : 1;  // 0x4
    unsigned long reserved : 23;  // 0x4
};

struct NV_MOSAIC_CAPS_V2 {
    unsigned long version;  // 0x0
    unsigned long bSupportsImmersiveGaming : 1;  // 0x4
    unsigned long bSupportsMosaic : 1;  // 0x4
    unsigned long bSupportsGlobalRotation : 1;  // 0x4
    unsigned long bSupportsPerDisplayRotation : 1;  // 0x4
    unsigned long bSupportsPerDisplaySettings : 1;  // 0x4
    unsigned long bSupportsOverlap : 1;  // 0x4
    unsigned long bSupportsGaps : 1;  // 0x4
    unsigned long bSupportsUnevenGapping : 1;  // 0x4
    unsigned long bSupportsPassiveStereo : 1;  // 0x4
    unsigned long bSupportsPixelShift : 1;  // 0x4
    unsigned long reserved : 22;  // 0x4
};

struct NV_MOSAIC_DISPLAY_DETAILS {
    unsigned long displayId;  // 0x0
    unsigned long problemFlags;  // 0x4
    unsigned long supportsRotation : 1;  // 0x8
    unsigned long reserved : 31;  // 0x8
};

struct _NV_MOSAIC_DISPLAY_CAPS_V1 {
    unsigned long version;  // 0x0
    unsigned long displayCount;  // 0x4
    NV_MOSAIC_DISPLAY_DETAILS displays[128];  // 0x8
    unsigned long displaySettingsCount;  // 0x608
    _NV_MOSAIC_DISPLAY_SETTING_V1 displaySettings[40];  // 0x60c
    unsigned long problemFlags;  // 0x92c
};

struct _NV_MOSAIC_DISPLAY_CAPS_V2 {
    unsigned long version;  // 0x0
    unsigned long displayCount;  // 0x4
    NV_MOSAIC_DISPLAY_DETAILS displays[128];  // 0x8
    unsigned long displaySettingsCount;  // 0x608
    _NV_MOSAIC_DISPLAY_SETTING_V1 displaySettings[1600];  // 0x60c
    unsigned long problemFlags;  // 0x830c
};

struct _NV_MOSAIC_DISPLAY_CAPS_V3 {
    unsigned long version;  // 0x0
    unsigned long displayCount;  // 0x4
    NV_MOSAIC_DISPLAY_DETAILS displays[128];  // 0x8
    unsigned long displaySettingsCount;  // 0x608
    NV_MOSAIC_DISPLAY_SETTING_V2 displaySettings[1600];  // 0x60c
    unsigned long problemFlags;  // 0x9c0c
};

struct NV_MOSAIC_DISPLAY_TOPO_STATUS {
    char displays[2048];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long errorFlags;  // 0x4
    unsigned long warningFlags;  // 0x8
    unsigned long displayCount;  // 0xc
};

struct NV_MOSAIC_TOPOLOGY {
    unsigned long version;  // 0x0
    unsigned long rowCount;  // 0x4
    unsigned long colCount;  // 0x8
    struct {
        NvPhysicalGpuHandle__ *hPhysicalGPU;
        unsigned long displayOutputId;
        long overlapX;
        long overlapY;
    } gpuLayout[8][8];  // 0x10
};

struct NV_MOSAIC_SUPPORTED_TOPOLOGIES {
    unsigned long version;  // 0x0
    unsigned long totalCount;  // 0x4
    NV_MOSAIC_TOPOLOGY topos[16];  // 0x8
};

struct _NV_GSYNC_CAPABILITIES_V1 {
    unsigned long version;  // 0x0
    unsigned long boardId;  // 0x4
    unsigned long revision;  // 0x8
    unsigned long capFlags;  // 0xc
};

enum _NVAPI_GSYNC_GPU_TOPOLOGY_CONNECTOR {
    NVAPI_GSYNC_GPU_TOPOLOGY_CONNECTOR_NONE,
    NVAPI_GSYNC_GPU_TOPOLOGY_CONNECTOR_PRIMARY,
    NVAPI_GSYNC_GPU_TOPOLOGY_CONNECTOR_SECONDARY,
    NVAPI_GSYNC_GPU_TOPOLOGY_CONNECTOR_TERTIARY,
    NVAPI_GSYNC_GPU_TOPOLOGY_CONNECTOR_QUARTERNARY,
};

enum _NVAPI_GSYNC_DISPLAY_SYNC_STATE {
    NVAPI_GSYNC_DISPLAY_SYNC_STATE_UNSYNCED,
    NVAPI_GSYNC_DISPLAY_SYNC_STATE_SLAVE,
    NVAPI_GSYNC_DISPLAY_SYNC_STATE_MASTER,
};

struct _NV_GSYNC_GPU {
    unsigned long version;  // 0x0
    NvPhysicalGpuHandle__ * hPhysicalGpu;  // 0x8
    _NVAPI_GSYNC_GPU_TOPOLOGY_CONNECTOR connector;  // 0x10
    NvPhysicalGpuHandle__ * hProxyPhysicalGpu;  // 0x18
    unsigned long isSynced : 1;  // 0x20
    unsigned long reserved : 31;  // 0x20
};

struct _NV_GSYNC_DISPLAY {
    unsigned long version;  // 0x0
    unsigned long displayId;  // 0x4
    unsigned long isMasterable : 1;  // 0x8
    unsigned long reserved : 31;  // 0x8
    _NVAPI_GSYNC_DISPLAY_SYNC_STATE syncState;  // 0xc
};

enum _NVAPI_GSYNC_POLARITY {
    NVAPI_GSYNC_POLARITY_RISING_EDGE,
    NVAPI_GSYNC_POLARITY_FALLING_EDGE,
    NVAPI_GSYNC_POLARITY_BOTH_EDGES,
};

enum _NVAPI_GSYNC_VIDEO_MODE {
    NVAPI_GSYNC_VIDEO_MODE_NONE,
    NVAPI_GSYNC_VIDEO_MODE_TTL,
    NVAPI_GSYNC_VIDEO_MODE_NTSCPALSECAM,
    NVAPI_GSYNC_VIDEO_MODE_HDTV,
    NVAPI_GSYNC_VIDEO_MODE_COMPOSITE,
};

enum _NVAPI_GSYNC_SYNC_SOURCE {
    NVAPI_GSYNC_SYNC_SOURCE_VSYNC,
    NVAPI_GSYNC_SYNC_SOURCE_HOUSESYNC,
};

struct _NV_GSYNC_DELAY {
    unsigned long version;  // 0x0
    unsigned long numLines;  // 0x4
    unsigned long numPixels;  // 0x8
    unsigned long maxLines;  // 0xc
    unsigned long minPixels;  // 0x10
};

struct _NV_GSYNC_CONTROL_PARAMS {
    unsigned long version;  // 0x0
    _NVAPI_GSYNC_POLARITY polarity;  // 0x4
    _NVAPI_GSYNC_VIDEO_MODE vmode;  // 0x8
    unsigned long interval;  // 0xc
    _NVAPI_GSYNC_SYNC_SOURCE source;  // 0x10
    unsigned long interlaceMode : 1;  // 0x14
    unsigned long reserved : 31;  // 0x14
    _NV_GSYNC_DELAY syncSkew;  // 0x18
    _NV_GSYNC_DELAY startupDelay;  // 0x2c
};

enum _NVAPI_GSYNC_DELAY_TYPE {
    NVAPI_GSYNC_DELAY_TYPE_UNKNOWN,
    NVAPI_GSYNC_DELAY_TYPE_SYNC_SKEW,
    NVAPI_GSYNC_DELAY_TYPE_STARTUP,
};

struct _NV_GSYNC_STATUS {
    unsigned long version;  // 0x0
    unsigned long bIsSynced;  // 0x4
    unsigned long bIsStereoSynced;  // 0x8
    unsigned long bIsSyncSignalAvailable;  // 0xc
};

enum _NVAPI_GSYNC_RJ45_IO {
    NVAPI_GSYNC_RJ45_OUTPUT,
    NVAPI_GSYNC_RJ45_INPUT,
    NVAPI_GSYNC_RJ45_UNUSED,
};

struct _NV_GSYNC_STATUS_PARAMS {
    unsigned long version;  // 0x0
    unsigned long refreshRate;  // 0x4
    _NVAPI_GSYNC_RJ45_IO RJ45_IO[2];  // 0x8
    unsigned long RJ45_Ethernet[2];  // 0x10
    unsigned long houseSyncIncoming;  // 0x18
    unsigned long bHouseSync;  // 0x1c
};

struct NV_GET_CURRENT_SLI_STATE {
    unsigned long version;  // 0x0
    unsigned long maxNumAFRGroups;  // 0x4
    unsigned long numAFRGroups;  // 0x8
    unsigned long currentAFRIndex;  // 0xc
    unsigned long nextFrameAFRIndex;  // 0x10
    unsigned long previousFrameAFRIndex;  // 0x14
    unsigned long bIsCurAFRGroupNew;  // 0x18
};

struct NVDX_ObjectHandle__ {
    int unused;  // 0x0
};

enum NVAPI_ALIAS_SURFACE_FLAG {
    NVAPI_ALIAS_SURFACE_FLAG_NONE,
    NVAPI_ALIAS_SURFACE_FLAG_USE_SUPER,
    NVAPI_ALIAS_SURFACE_FLAG_MASK = 1,
};

enum _NVAPI_D3D_SETRESOURCEHINT_CATEGORY {
    NVAPI_D3D_SRH_CATEGORY_SLI = 1,
};

enum _NVAPI_D3D_SETRESOURCEHINT_SLI {
    NVAPI_D3D_SRH_SLI_APP_CONTROLLED_INTERFRAME_CONTENT_SYNC = 1,
    NVAPI_D3D_SRH_SLI_ASK_FOR_BROADCAST_USAGE,
};

enum _NVAPI_D3D_RESOURCERENDERING_FLAG {
    NVAPI_D3D_RR_FLAG_DEFAULTS,
    NVAPI_D3D_RR_FLAG_FORCE_DISCARD_CONTENT,
    NVAPI_D3D_RR_FLAG_FORCE_KEEP_CONTENT,
    NVAPI_D3D_RR_FLAG_MULTI_FRAME = 4,
};

enum _NVAPI_D3D_QUERY_TYPE {
    NVAPI_D3D_QUERY_TYPE_RESERVED0,
    NVAPI_D3D_QUERY_TYPE_RESERVED1,
    NVAPI_D3D_QUERY_TYPE_RESERVED2,
    NVAPI_D3D_QUERY_TYPE_RESERVED3,
    NVAPI_D3D_QUERY_TYPE_ROP_TIMESTAMP,
};

enum _NVAPI_D3D_QUERY_GETDATA_FLAGS {
    NVAPI_D3D_QUERY_GETDATA_FLUSH,
    NVAPI_D3D_QUERY_GETDATA_DONOTFLUSH,
};

enum _NV_PATH_DATATYPE {
    NV_BYTE,
    NV_UNSIGNED_BYTE,
    NV_SHORT,
    NV_UNSIGNED_SHORT,
    NV_INT,
    NV_UNSIGNED_INT,
    NV_FLOAT,
    NV_FIXED,
};

enum _NV_PATH_PARAMTYPE {
    PATH_QUALITY_NV = 0x8ed8,
    FILL_RULE_NV,
    STROKE_CAP0_STYLE_NV = 0x8ee0,
    STROKE_CAP1_STYLE_NV,
    STROKE_CAP2_STYLE_NV,
    STROKE_CAP3_STYLE_NV,
    STROKE_JOIN_STYLE_NV = 0x8ee8,
    STROKE_MITER_LIMIT_NV,
};

enum _NV_PATH_FILLRULE {
    EVEN_ODD_NV = 0x8ef0,
    NON_ZERO_NV,
};

enum _NV_PATH_CAPSTYLE {
    CAP_BUTT_NV = 0x8ef4,
    CAP_ROUND_NV,
    CAP_SQUARE_NV,
    CAP_TRIANGLE_NV,
};

enum _NV_PATH_JOINSTYLE {
    JOIN_MITER_NV = 0x8efc,
    JOIN_ROUND_NV,
    JOIN_BEVEL_NV,
    JOIN_CLIPPED_MITER_NV,
};

enum _NV_PATH_TARGETTYPE {
    MATRIX_PATH_TO_CLIP_NV = 0x8f04,
    MATRIX_STROKE_TO_PATH_NV,
    MATRIX_PATH_COORD0_NV = 0x8f08,
    MATRIX_PATH_COORD1_NV,
    MATRIX_PATH_COORD2_NV,
    MATRIX_PATH_COORD3_NV,
};

enum _NV_PATH_MODE {
    FILL_PATH_NV = 0x8f18,
    STROKE_PATH_NV,
};

enum _NV_PATH_CMD {
    MOVE_TO_NV,
    LINE_TO_NV,
    QUADRATIC_BEZIER_TO_NV,
    CUBIC_BEZIER_TO_NV,
    START_MARKER_NV = 32,
    CLOSE_NV,
    STROKE_CAP0_NV = 64,
    STROKE_CAP1_NV,
    STROKE_CAP2_NV,
    STROKE_CAP3_NV,
};

struct _NV_OVLY_SURFS_INFO {
    NVDX_ObjectHandle__ * handle[6];  // 0x0
    unsigned int numSurfs;  // 0x30
};

struct NV_DX_CREATE_VIDEO_PARAMS1 {
    unsigned long version;  // 0x0
    unsigned long cvFlags;  // 0x4
    unsigned long flipQueueHint;  // 0x8
    unsigned long maxSrcWidth;  // 0xc
    unsigned long maxSrcHeight;  // 0x10
};

struct NV_DX_CREATE_VIDEO_PARAMS2 {
    unsigned long version;  // 0x0
    unsigned long cvFlags;  // 0x4
    unsigned long flipQueueHint;  // 0x8
    unsigned long maxSrcWidth;  // 0xc
    unsigned long maxSrcHeight;  // 0x10
    unsigned long dwNumOvlSurfs;  // 0x14
    NVDX_ObjectHandle__ * hOvlSurfs[6];  // 0x18
};

struct NV_DX_PRESENT_VIDEO_PARAMS1 {
    unsigned long version;  // 0x0
    NVDX_ObjectHandle__ * surfaceHandle;  // 0x8
    unsigned long pvFlags;  // 0x10
    unsigned long colourKey;  // 0x14
    unsigned long timeStampLow;  // 0x18
    unsigned long timeStampHigh;  // 0x1c
    unsigned long flipRate;  // 0x20
    NvSBox srcUnclipped;  // 0x24
    NvSBox srcClipped;  // 0x34
    NvSBox dst;  // 0x44
};

enum _NV_STEREO_VIDEO_FORMAT {
    NV_STEREO_VIDEO_FORMAT_NOT_STEREO,
    NV_STEREO_VIDEO_FORMAT_SIDE_BY_SIDE_LR,
    NV_STEREO_VIDEO_FORMAT_SIDE_BY_SIDE_RL,
    NV_STEREO_VIDEO_FORMAT_TOP_BOTTOM_LR,
    NV_STEREO_VIDEO_FORMAT_TOP_BOTTOM_RL,
    NV_STEREO_VIDEO_FORMAT_ROW_INTERLEAVE_LR,
    NV_STEREO_VIDEO_FORMAT_ROW_INTERLEAVE_RL,
    NV_STEREO_VIDEO_FORMAT_TWO_FRAMES_LR,
    NV_STEREO_VIDEO_FORMAT_MONO_PLUS_OFFSET,
    NV_STEREO_VIDEO_FORMAT_LAST,
};

struct _NV_DX_VIDEO_STEREO_INFO {
    unsigned long dwVersion;  // 0x0
    NVDX_ObjectHandle__ * hSurface;  // 0x8
    NVDX_ObjectHandle__ * hLinkedSurface;  // 0x10
    _NV_STEREO_VIDEO_FORMAT eFormat;  // 0x18
    int sViewOffset;  // 0x1c
    int bStereoEnable;  // 0x20
};

enum _NV_GAMUT_FORMAT {
    NV_GAMUT_FORMAT_VERTICES,
    NV_GAMUT_FORMAT_RANGE,
};

struct _NV_GAMUT_METADATA_RANGE {
    unsigned long GBD_Color_Space : 3;  // 0x0
    unsigned long GBD_Color_Precision : 2;  // 0x0
    unsigned long Rsvd : 2;  // 0x0
    unsigned long Format_Flag : 1;  // 0x0
    unsigned long Min_Red_Data : 12;  // 0x0
    unsigned long Max_Red_Data : 12;  // 0x0
    unsigned long Min_Green_Data : 12;  // 0x4
    unsigned long Max_Green_Data : 12;  // 0x4
    unsigned long Min_Blue_Data : 12;  // 0x8
    unsigned long Max_Blue_Data : 12;  // 0x8
};

struct _NV_GAMUT_METADATA_VERTICES {
    unsigned long GBD_Color_Space : 3;  // 0x0
    unsigned long GBD_Color_Precision : 2;  // 0x0
    unsigned long Rsvd : 1;  // 0x0
    unsigned long Facet_Mode : 1;  // 0x0
    unsigned long Format_Flag : 1;  // 0x0
    unsigned long Number_Vertices_H : 8;  // 0x0
    unsigned long Number_Vertices_L : 8;  // 0x0
    unsigned long Black_Y_R : 12;  // 0x4
    unsigned long Black_Cb_G : 12;  // 0x4
    unsigned long Black_Cr_B : 12;  // 0x8
    unsigned long Red_Y_R : 12;  // 0x8
    unsigned long Red_Cb_G : 12;  // 0xc
    unsigned long Red_Cr_B : 12;  // 0xc
    unsigned long Green_Y_R : 12;  // 0x10
    unsigned long Green_Cb_G : 12;  // 0x10
    unsigned long Green_Cr_B : 12;  // 0x14
    unsigned long Blue_Y_R : 12;  // 0x14
    unsigned long Blue_Cb_G : 12;  // 0x18
    unsigned long Blue_Cr_B : 12;  // 0x18
};

struct _NV_GAMUT_METADATA {
    union {
        _NV_GAMUT_METADATA_RANGE rangeData;
        _NV_GAMUT_METADATA_VERTICES verticesData;
    } data;
};

enum _NVAPI_SURFACE_LAYOUT {
    NVAPI_SURFACE_LAYOUT_BL,
    NVAPI_SURFACE_LAYOUT_PL,
    NVAPI_SURFACE_LAYOUT_TILED,
};

struct _NVAPI_SURFACE_LAYOUT_STRUCT {
    int bEnableLayoutOverride;  // 0x0
    _NVAPI_SURFACE_LAYOUT slLayout;  // 0x4
    unsigned long reserved[4];  // 0x8
};

enum _NV_CODEC {
    NV_CODEC_TYPE_NONE,
    NV_CODEC_TYPE_MPEG2,
    NV_CODEC_TYPE_H264,
    NV_CODEC_TYPE_VC1,
    NV_CODEC_TYPE_MVC,
};

struct _NVAPI_VIDEO_SRC_INFO {
    unsigned long srcWidth;  // 0x0
    unsigned long srcHeight;  // 0x4
    _NV_CODEC codecType;  // 0x8
    unsigned long avgBitrate;  // 0xc
    unsigned __int64 reserved1;  // 0x10
    unsigned __int64 reserved2;  // 0x18
};

struct _NVAPI_DESKTOP_RES {
    unsigned long width;  // 0x0
    unsigned long height;  // 0x4
    unsigned long bitsPerPixel;  // 0x8
    unsigned long refreshRate;  // 0xc
    unsigned __int64 reserved1;  // 0x10
    unsigned __int64 reserved2;  // 0x18
};

struct _NVAPI_VIDEO_PROCESSING_CAPS {
    unsigned __int64 deinterlaceMode;  // 0x0
    unsigned __int64 videoEnhance;  // 0x8
    unsigned __int64 colorControl;  // 0x10
    unsigned __int64 gamma;  // 0x18
    unsigned __int64 miscCaps;  // 0x20
    unsigned __int64 reserved1;  // 0x28
    unsigned __int64 reserved2;  // 0x30
    unsigned __int64 reserved3;  // 0x38
};

struct _NVAPI_VIDEO_CAPS {
    unsigned long maxFlipRate;  // 0x0
    _NV_CODEC hwDecode;  // 0x4
    unsigned __int64 vidFeature;  // 0x8
    unsigned long perfLevel;  // 0x10
    unsigned long numVidProfiles;  // 0x14
    unsigned long maxResPixels;  // 0x18
    unsigned long reserved1;  // 0x1c
    _NVAPI_VIDEO_PROCESSING_CAPS vidProcCaps[4];  // 0x20
};

struct _NVAPI_VIDEO_CAPS_PACKET {
    unsigned long packetVer;  // 0x0
    unsigned long numVidStreams;  // 0x4
    _NVAPI_VIDEO_SRC_INFO vidSrcInfo[4];  // 0x8
    _NVAPI_DESKTOP_RES res[4];  // 0x88
    unsigned __int64 renderMode;  // 0x108
    unsigned __int64 totalFB;  // 0x110
    unsigned short NumExtOvlBufNeeded;  // 0x118
    unsigned short reserved1;  // 0x11a
    unsigned long reserved2;  // 0x11c
    _NVAPI_VIDEO_CAPS videoCaps[4];  // 0x120
};

struct _NV_DX_VIDEO_CAPS {
    unsigned long version;  // 0x0
    _NVAPI_VIDEO_CAPS_PACKET videoCapsPacket;  // 0x8
};

enum _NVAPI_D3D9_QUERY_COMMAND {
    NVAPI_D3D9_QUERY_NULL_CMD,
    NVAPI_D3D9_QUERY_STEREO_INFO_CMD,
    NVAPI_D3D9_QUERY_COLOR_INFO_CMD,
};

enum _NV_QUERY_STEREO_INFO_FORMAT {
    NVAPI_QUERY_STEREO_INFO_FORMAT_NOT_STEREO,
    NVAPI_QUERY_STEREO_INFO_FORMAT_SIDE_BY_SIDE_LR,
    NVAPI_QUERY_STEREO_INFO_FORMAT_SIDE_BY_SIDE_RL,
    NVAPI_QUERY_STEREO_INFO_FORMAT_TOP_BOTTOM_LR = 4,
    NVAPI_QUERY_STEREO_INFO_FORMAT_TOP_BOTTOM_RL = 8,
    NVAPI_QUERY_STEREO_INFO_FORMAT_ROW_INTERLEAVE_LR = 16,
    NVAPI_QUERY_STEREO_INFO_FORMAT_ROW_INTERLEAVE_RL = 32,
    NVAPI_QUERY_STEREO_INFO_FORMAT_TWO_FRAMES_LR = 64,
    NVAPI_QUERY_STEREO_INFO_FORMAT_MONO_PLUS_OFFSET = 128,
};

struct _NVAPI_QUERY_STEREO_INFO {
    unsigned long dwFormats;  // 0x0
    unsigned long bIsSupported : 1;  // 0x4
    unsigned long bIsEnabled : 1;  // 0x4
    unsigned long dwReserved1 : 30;  // 0x4
    unsigned long dwReserved2[4];  // 0x8
};

enum _NVAPI_QUERY_COLOR_INFO_COLORSPACE {
    NVAPI_QUERY_COLOR_INFO_COLORSPACE_NONE,
    NVAPI_QUERY_COLOR_INFO_COLORSPACE_601,
    NVAPI_QUERY_COLOR_INFO_COLORSPACE_709,
    NVAPI_QUERY_COLOR_INFO_COLORSPACE_RGB = 4,
};

struct _NVAPI_QUERY_COLOR_INFO {
    unsigned long dwColorSpaces;  // 0x0
    unsigned long dwReserved[4];  // 0x4
};

struct _NVAPI_DX_QUERY_VIDEO_INFO {
    unsigned long dwVersion;  // 0x0
    _NVAPI_D3D9_QUERY_COMMAND eQueryCommand;  // 0x4
    union {
        _NVAPI_QUERY_STEREO_INFO stStereoInfo;  // 0x8
        _NVAPI_QUERY_COLOR_INFO stColorInfo;  // 0x8
    };
};

enum _NVAPI_SETRESOURCEHINT_CATEGORY {
    NvApiHints_Sli = 1,
};

enum _NVAPI_SETRESOURCEHINT_SLI_HINTS {
    NvApiHints_Sli_InterframeAwareForTexturing = 1,
};

enum _NVAPI_VIDEO_STATE_COMPONENT_ID {
    NVAPI_VIDEO_STATE_COMPONENT_ID_NONE = -1,
    NVAPI_VIDEO_STATE_COMPONENT_BRIGHTNESS,
    NVAPI_VIDEO_STATE_COMPONENT_CONTRAST,
    NVAPI_VIDEO_STATE_COMPONENT_HUE,
    NVAPI_VIDEO_STATE_COMPONENT_SATURATION,
    NVAPI_VIDEO_STATE_COMPONENT_COLORTEMP,
    NVAPI_VIDEO_STATE_COMPONENT_Y_GAMMA,
    NVAPI_VIDEO_STATE_COMPONENT_RGB_GAMMA_R,
    NVAPI_VIDEO_STATE_COMPONENT_RGB_GAMMA_G,
    NVAPI_VIDEO_STATE_COMPONENT_RGB_GAMMA_B,
    NVAPI_VIDEO_STATE_COMPONENT_COLOR_SPACE,
    NVAPI_VIDEO_STATE_COMPONENT_COLOR_RANGE,
    NVAPI_VIDEO_STATE_COMPONENT_PLAYBACK_PROFILE,
    NVAPI_VIDEO_STATE_COMPONENT_DEINTERLACE,
    NVAPI_VIDEO_STATE_COMPONENT_SCALING,
    NVAPI_VIDEO_STATE_COMPONENT_CADENCE,
    NVAPI_VIDEO_STATE_COMPONENT_NOISE_REDUCE,
    NVAPI_VIDEO_STATE_COMPONENT_EDGE_ENHANCE,
    NVAPI_VIDEO_STATE_COMPONENT_OVERDRIVE,
    NVAPI_VIDEO_STATE_COMPONENT_SPLITSCREEN,
    NVAPI_VIDEO_STATE_COMPONENT_DEBLOCKING,
    NVAPI_VIDEO_STATE_COMPONENT_DYNAMIC_CONTRAST,
    NVAPI_VIDEO_STATE_COMPONENT_GREEN_STRETCH,
    NVAPI_VIDEO_STATE_COMPONENT_BLUE_STRETCH,
    NVAPI_VIDEO_STATE_COMPONENT_SKIN_TONE_CORRECTION,
    NVAPI_VIDEO_STATE_COMPONENT_GAMUT_REMAPPING,
    NVAPI_VIDEO_STATE_COMPONENT_2DTO3D,
    NVAPI_VIDEO_STATE_COMPONENT_3D_ANALYSIS,
    NVAPI_VIDEO_STATE_COMPONENT_FRC,
    NVAPI_VIDEO_STATE_COMPONENT_BEN,
    NVAPI_VIDEO_STATE_COMPONENT_ID_LAST,
};

enum _NVAPI_VIDEO_COMPONENT_ALGORITHM {
    VIDEO_COMP_ALGO_COLOR_SPACE_601,
    VIDEO_COMP_ALGO_COLOR_SPACE_709,
    VIDEO_COMP_ALGO_COLOR_SPACE_CUSTOM_04 = 68,
    VIDEO_COMP_ALGO_COLOR_RANGE_STD = 0,
    VIDEO_COMP_ALGO_COLOR_RANGE_EXT,
    VIDEO_COMP_ALGO_PLAYBACK_PROFILE_NONE = 0,
    VIDEO_COMP_ALGO_PLAYBACK_PROFILE_ADOBE_FLASH_9,
    VIDEO_COMP_ALGO_DEINTERLACE_NONE = 0,
    VIDEO_COMP_ALGO_DEINTERLACE_BOB,
    VIDEO_COMP_ALGO_DEINTERLACE_WEAVE,
    VIDEO_COMP_ALGO_DEINTERLACE_SIMPLE_ADAPTIVE,
    VIDEO_COMP_ALGO_DEINTERLACE_GRADIENT_SIMPLE,
    VIDEO_COMP_ALGO_DEINTERLACE_GRADIENT_FULL,
    VIDEO_COMP_ALGO_DEINTERLACE_ADAPTIVE_FOUR_FIELD,
    VIDEO_COMP_ALGO_DEINTERLACE_DIR_SPATIAL,
    VIDEO_COMP_ALGO_DEINTERLACE_ADVANCED,
    VIDEO_COMP_ALGO_DEINTERLACE_GPU_CAPABLE,
    VIDEO_COMP_ALGO_DEINTERLACE_MEDIAN,
    VIDEO_COMP_ALGO_DEINTERLACE_DIR_SPATIAL_LIGHT,
    VIDEO_COMP_ALGO_DEINTERLACE_DIR_SPATIAL_SD,
    VIDEO_COMP_ALGO_DEINTERLACE_DIR_SPATIAL_HD,
    VIDEO_COMP_ALGO_DEINTERLACE_ONE_PASS,
    VIDEO_COMP_ALGO_DEINTERLACE_COMPUTE,
    VIDEO_COMP_ALGO_DEINTERLACE_CUSTOM_00 = 64,
    VIDEO_COMP_ALGO_DEINTERLACE_CUSTOM_01,
    VIDEO_COMP_ALGO_SCALING_ALG_SIMPLE = 0,
    VIDEO_COMP_ALGO_SCALING_ALG_4x4FILTER,
    VIDEO_COMP_ALGO_SCALING_ALG_8x8FILTER,
    VIDEO_COMP_ALGO_SCALING_ALG_CUSTOM_00 = 64,
    VIDEO_COMP_ALGO_SCALING_ALG_CUSTOM_01,
    VIDEO_COMP_ALGO_CADENCE_NONE = 0,
    VIDEO_COMP_ALGO_CADENCE_SIMPLE,
    VIDEO_COMP_ALGO_CADENCE_VOF,
    VIDEO_COMP_ALGO_CADENCE_COMPUTE,
    VIDEO_COMP_ALGO_CADENCE_GPU_CAPABLE,
    VIDEO_COMP_ALGO_NOISE_REDUCE_PUREVIDEO = 0,
    VIDEO_COMP_ALGO_NOISE_REDUCE_CUSTOM_00 = 64,
    VIDEO_COMP_ALGO_NOISE_REDUCE_CUSTOM_01,
    VIDEO_COMP_ALGO_EDGE_ENHANCE_PUREVIDEO = 0,
    VIDEO_COMP_ALGO_EDGE_ENHANCE_CUSTOM_00 = 64,
    VIDEO_COMP_ALGO_EDGE_ENHANCE_CUSTOM_01,
    VIDEO_COMP_ALGO_OVERDRIVE_SIMPLE = 0,
    VIDEO_COMP_ALGO_SPLITSCREEN_TYPE_NORMAL = 0,
    VIDEO_COMP_ALGO_SPLITSCREEN_TYPE_REPEATED,
    VIDEO_COMP_ALGO_SPLITSCREEN_TYPE_ON_MIRROR,
    VIDEO_COMP_ALGO_DYNAMIC_CONTRAST_PRESET_NONE = 0,
    VIDEO_COMP_ALGO_DYNAMIC_CONTRAST_PRESET_LOW,
    VIDEO_COMP_ALGO_DYNAMIC_CONTRAST_PRESET_MEDIUM,
    VIDEO_COMP_ALGO_DYNAMIC_CONTRAST_PRESET_HIGH,
    VIDEO_COMP_ALGO_GREEN_STRETCH_PRESET_NONE = 0,
    VIDEO_COMP_ALGO_GREEN_STRETCH_PRESET_LOW,
    VIDEO_COMP_ALGO_GREEN_STRETCH_PRESET_MEDIUM,
    VIDEO_COMP_ALGO_GREEN_STRETCH_PRESET_HIGH,
    VIDEO_COMP_ALGO_BLUE_STRETCH_PRESET_NONE = 0,
    VIDEO_COMP_ALGO_BLUE_STRETCH_PRESET_LOW,
    VIDEO_COMP_ALGO_BLUE_STRETCH_PRESET_MEDIUM,
    VIDEO_COMP_ALGO_BLUE_STRETCH_PRESET_HIGH,
    VIDEO_COMP_ALGO_SKIN_TONE_CORRECTION_PRESET_NONE = 0,
    VIDEO_COMP_ALGO_SKIN_TONE_CORRECTION_PRESET_SQUEEZE,
    VIDEO_COMP_ALGO_SKIN_TONE_CORRECTION_PRESET_RED,
    VIDEO_COMP_ALGO_SKIN_TONE_CORRECTION_PRESET_YELLOW,
    VIDEO_COMP_ALGO_GAMUT_REMAPPING_CUSTOM_00 = 64,
    VIDEO_COMP_ALGO_GAMUT_REMAPPING_CUSTOM_01,
    VIDEO_COMP_ALGO_2DTO3D_CUSTOM_00 = 64,
    VIDEO_COMP_ALGO_2DTO3D_CUSTOM_01,
    VIDEO_COMP_ALGO_3D_ANALYSIS_CUSTOM_00 = 64,
    VIDEO_COMP_ALGO_3D_ANALYSIS_CUSTOM_01,
    VIDEO_COMP_ALGO_FRC_CUSTOM_00 = 64,
    VIDEO_COMP_ALGO_FRC_CUSTOM_01,
    VIDEO_COMP_ALGO_BEN_CUSTOM_00 = 64,
    VIDEO_COMP_ALGO_BEN_CUSTOM_01,
};

enum _NVAPI_VIDEO_COMPONENT_ENABLE {
    VIDEO_COMP_ENA_480i = 1,
    VIDEO_COMP_ENA_480p,
    VIDEO_COMP_ENA_576i = 4,
    VIDEO_COMP_ENA_576p = 8,
    VIDEO_COMP_ENA_720p = 16,
    VIDEO_COMP_ENA_1080i = 32,
    VIDEO_COMP_ENA_1080p = 64,
};

struct _NVAPI_GET_VIDEO_STATE_COMPONENT {
    unsigned long version;  // 0x0
    unsigned long componentID;  // 0x4
    unsigned long bIsSupported : 1;  // 0x8
    unsigned long bIsOverridenByUser : 1;  // 0x8
    unsigned long reserved1 : 30;  // 0x8
    unsigned long isEnabled;  // 0xc
    unsigned long minValue;  // 0x10
    unsigned long maxValue;  // 0x14
    unsigned long totalSteps;  // 0x18
    unsigned long defaultValue;  // 0x1c
    unsigned long unityValue;  // 0x20
    unsigned long currentValueActive;  // 0x24
    unsigned __int64 defaultAlgo;  // 0x28
    unsigned __int64 currentAlgoActive;  // 0x30
    union {
        unsigned __int64 qwReserved[9];  // 0x38
        struct {
            unsigned long dwAppKey;
            unsigned long bTopPriority : 1;
            unsigned long bHasCustomAlgo : 1;
            unsigned long bReserved : 30;
            struct {
                unsigned __int64 pData;
                unsigned long dwSize;
            } customAlgo;
        } appInfo;
    };
};

enum _NVAPI_VIDEO_COMP_RETURN_STATUS {
    VIDEO_COMP_STATUS_SUCCESS,
    VIDEO_COMP_STATUS_UNSUCCESSFUL,
    VIDEO_COMP_STATUS_COMPONENT_NOT_SUPPORTED,
    VIDEO_COMP_STATUS_VALUE_OUT_OF_RANGE = 4,
    VIDEO_COMP_STATUS_ALGO_NOT_RECOGNIZED = 8,
    VIDEO_COMP_STATUS_OVERRIDDEN_BY_USER = 16,
    VIDEO_COMP_STATUS_Y_GAMMA_ENABLED = 32,
    VIDEO_COMP_STATUS_RGB_GAMMA_ENABLED = 64,
};

struct _NVAPI_SET_VIDEO_STATE_COMPONENT {
    unsigned long version;  // 0x0
    unsigned long componentID;  // 0x4
    unsigned long enable;  // 0x8
    unsigned long setToValue;  // 0xc
    unsigned __int64 setToAlgo;  // 0x10
    unsigned long retStatus;  // 0x18
    unsigned long reserved;  // 0x1c
    union {
        unsigned __int64 qwReserved[4];  // 0x20
        struct {
            unsigned long dwAppKey;
            unsigned long bTopPriority : 1;
            unsigned long bHasCustomAlgo : 1;
            unsigned long bReserved : 30;
            struct {
                unsigned __int64 pData;
                unsigned long dwSize;
            } customAlgo;
        } appInfo;
    };
};

enum _NVAPI_VIDEO_FEATURE {
    NVAPI_VF_UNKNOWN,
    NVAPI_VF_MPEG2SDDecodeAcceleration,
    NVAPI_VF_MPEG2HDDecodeAcceleration,
    NVAPI_VF_VC1SDDecodeAcceleration,
    NVAPI_VF_VC1HDDecodeAcceleration,
    NVAPI_VF_H264SDDecodeAcceleration,
    NVAPI_VF_H264HDDecodeAcceleration,
    NVAPI_VF_WMV9SDDecodeAcceleration,
    NVAPI_VF_WMV9HDDecodeAcceleration,
    NVAPI_VF_ProcAmp,
    NVAPI_VF_ColorTemperatureCorrection,
    NVAPI_VF_ColorSpaceConversion,
    NVAPI_VF_GammaCorrection,
    NVAPI_VF_OverDrive,
    NVAPI_VF_DynamicContrastEnhancement,
    NVAPI_VF_StretchBlueGreenSkin,
    NVAPI_VF_AdaptiveDeInterlacing,
    NVAPI_VF_NoiseReduction,
    NVAPI_VF_EdgeEnhancement,
    NVAPI_VF_InverseTelecine,
    NVAPI_VF_Scaling,
    NVAPI_VF_VideoMirror,
    NVAPI_VF_Blend,
    NVAPI_VF_DxvaHDTest,
    NVAPI_VF_GamutRemap,
    NVAPI_VF_MftXcode,
    NVAPI_VF_SkinToneCorrection,
    NVAPI_VF_MftYUY2Xcode,
    NVAPI_VF_MftDivxXcode,
    NVAPI_VF_MftWmv9Encode,
    NVAPI_VF_DynamicPState,
    NVAPI_VF_PostProcessVIC,
    NVAPI_VF_MVCHDDecodeAcceleration,
    NVAPI_VF_SVCHDDecodeAcceleration,
    NVAPI_VF_SimpleScaling,
    NVAPI_VF_VP8HDDecodeAcceleration,
    NVAPI_VF_VP9HDDecodeAcceleration,
    NVAPI_VF_ID_LAST,
};

enum _NVAPI_VIDEO_ENGINES {
    NVAPI_VE_UNKNOWN,
    NVAPI_VE_PixelShader,
    NVAPI_VE_MPEG2Decoder,
    NVAPI_VE_VideoProcessor1,
    NVAPI_VE_VideoProcessor2,
    NVAPI_VE_MSDEC,
    NVAPI_VE_VIC,
};

enum _NVAPI_VIDEO_DRIVER_ENTRY_POINT {
    NVAPI_EP_UNKNOWN,
    NVAPI_EP_DecodeEndFrame,
    NVAPI_EP_OverlayTransfer,
    NVAPI_EP_DIBlitEx,
    NVAPI_EP_VideoProcessBlt,
    NVAPI_EP_D3DBlt,
    NVAPI_EP_Blit32,
    NVAPI_EP_VPBltHD,
};

enum _NVAPI_VIDEO_FEATURE_GET_FLAG {
    NVAPI_VF_GET_COUNT,
    NVAPI_VF_GET_DETAILS,
};

struct _NVAPI_VIDEO_FEATURE_DETAILS {
    _NVAPI_VIDEO_FEATURE eFeature;  // 0x0
    _NVAPI_VIDEO_ENGINES eEngine;  // 0x4
    _NVAPI_VIDEO_DRIVER_ENTRY_POINT eEntryPoint;  // 0x8
    unsigned long dwReserved;  // 0xc
};

struct _NVAPI_VID_FEATURE_STRINGS {
    _NVAPI_VIDEO_FEATURE eFeature;  // 0x0
    char szFeature[64];  // 0x4
    char szEngine[64];  // 0x44
    char szDrvEntryPoint[64];  // 0x84
    char szReserved1[64];  // 0xc4
};

struct _NVAPI_VIDEO_FEATURE_DESCRIPTOR {
    unsigned long version;  // 0x0
    _NVAPI_VIDEO_FEATURE_GET_FLAG eVideoFeatureGetID;  // 0x4
    unsigned long dwVFCount;  // 0x8
    unsigned long dwStartVFCount;  // 0xc
    _NVAPI_VIDEO_FEATURE_DETAILS astFeatureDetails[3];  // 0x10
    unsigned long adwReserved[4];  // 0x40
};

struct _NVAPI_DX_VIDEO_FEATURE_DETAILS {
    unsigned long version;  // 0x0
    _NVAPI_VIDEO_FEATURE_DESCRIPTOR videoFeaturesPacket;  // 0x4
    _NVAPI_VID_FEATURE_STRINGS astFeatureDescNames[3];  // 0x54
};

enum _NV_SLI_MODE {
    NV_SLI_RENDERING_MODE_AUTOSELECT,
    NV_SLI_RENDERING_MODE_AFR,
    NV_SLI_RENDERING_MODE_SFR,
    NV_SLI_RENDERING_MODE_SINGLE,
    NV_SLI_RENDERING_MODE_AFR_OF_SFR,
};

struct NV_SLI_INFO {
    unsigned long version;  // 0x0
    _NV_SLI_MODE mode;  // 0x4
    unsigned long gpus;  // 0x8
};

enum NVAPI_VIDSURF_ENCRYPT_COMMANDS {
    NVAPI_VIDSURF_ENCRYPT_CMD_NULL,
    NVAPI_VIDSURF_ENCRYPT_CMD_GET_GUID_COUNT,
    NVAPI_VIDSURF_ENCRYPT_CMD_GET_GUIDS,
    NVAPI_VIDSURF_ENCRYPT_CMD_SET_GUID,
    NVAPI_VIDSURF_ENCRYPT_CMD_ENABLE,
    NVAPI_VIDSURF_ENCRYPT_CMD_SET_KEY,
    NVAPI_VIDSURF_ENCRYPT_CMD_SET_IV,
};

struct NVAPI_VIDSURF_ENCRYPT_CTRL_GET_GUID_COUNT {
    unsigned long dwGuidCount;  // 0x0
};

struct NVAPI_VIDSURF_ENCRYPT_CTRL_GET_GUIDS {
    _GUID guids[4];  // 0x0
};

struct NVAPI_VIDSURF_ENCRYPT_CTRL_SET_GUID {
    _GUID guid;  // 0x0
};

struct NVAPI_VIDSURF_ENCRYPT_CTRL_ENABLE {
    unsigned long * pSurface;  // 0x0
    unsigned long bEnable;  // 0x8
};

struct NVAPI_VIDSURF_ENCRYPT_CTRL_SET_KEY {
    unsigned long dwEncryptKeyProtectionMode;  // 0x0
    unsigned long dwEncryptKeyProtectionIdentifier;  // 0x4
    unsigned long dwKey[4];  // 0x8
};

struct NVAPI_VIDSURF_ENCRYPT_CTRL_SET_IV {
    unsigned long dwEncryptKeyProtectionMode;  // 0x0
    unsigned long dwEncryptKeyProtectionIdentifier;  // 0x4
    unsigned long dwIV[4];  // 0x8
};

struct NVAPI_VIDSURF_ENCRYPT_CTRL_PARAMS {
    unsigned long version;  // 0x0
    unsigned long dwCommand;  // 0x4
    union {
        NVAPI_VIDSURF_ENCRYPT_CTRL_GET_GUID_COUNT GetGuidCount;  // 0x8
        NVAPI_VIDSURF_ENCRYPT_CTRL_GET_GUIDS GetGuids;  // 0x8
        NVAPI_VIDSURF_ENCRYPT_CTRL_SET_GUID SetGuid;  // 0x8
        NVAPI_VIDSURF_ENCRYPT_CTRL_ENABLE Enable;  // 0x8
        NVAPI_VIDSURF_ENCRYPT_CTRL_SET_KEY SetKey;  // 0x8
        NVAPI_VIDSURF_ENCRYPT_CTRL_SET_IV SetIV;  // 0x8
    };
};

enum _NVAPI_D3D9_DMA_COMMANDS {
    NVAPI_D3D9_DMA_CMD_NULL,
    NVAPI_D3D9_DMA_CMD_DESCRIBE,
    NVAPI_D3D9_DMA_CMD_MAP,
    NVAPI_D3D9_DMA_CMD_UNMAP,
    NVAPI_D3D9_DMA_CMD_REG_EVENT,
    NVAPI_D3D9_DMA_CMD_UNREG_EVENT,
    NVAPI_D3D9_DMA_CMD_TRANSFER,
    NVAPI_D3D9_DMA_CMD_COLOR_MATRIX,
};

enum _NVAPI_D3D9_DMA_TRANSFER_DIR {
    NVAPI_D3D9_DMA_TRANSFER_DIR_UPLOAD,
    NVAPI_D3D9_DMA_TRANSFER_DIR_DOWNLOAD,
};

enum _NVAPI_D3D9_DMA_TRANSFER_TYPE {
    NVAPI_D3D9_DMA_TRANSFER_TYPE_PROGRESSIVE,
    NVAPI_D3D9_DMA_TRANSFER_TYPE_INTERLACED,
    NVAPI_D3D9_DMA_TRANSFER_TYPE_BOB_TOP_FIELD,
    NVAPI_D3D9_DMA_TRANSFER_TYPE_BOB_BTM_FIELD,
};

enum _NVAPI_D3D9_DMA_COLOR_MATRIX_FLAGS {
    NVAPI_D3D9_DMA_COLOR_MATRIX_FLAGS_STD_601 = 1,
    NVAPI_D3D9_DMA_COLOR_MATRIX_FLAGS_STD_709,
    NVAPI_D3D9_DMA_COLOR_MATRIX_FLAGS_STD_240 = 4,
    NVAPI_D3D9_DMA_COLOR_MATRIX_FLAGS_STD_CUSTOM = 8,
    NVAPI_D3D9_DMA_COLOR_MATRIX_FLAGS_RANGE_FULL = 16,
    NVAPI_D3D9_DMA_COLOR_MATRIX_FLAGS_RANGE_LIM = 32,
};

struct _NVAPI_D3D9_DMA_DESCRIBE_PARAMS {
    unsigned long dwWidth;  // 0x0
    unsigned long dwHeight;  // 0x4
    unsigned long dwFormat;  // 0x8
    unsigned long dwPitch;  // 0xc
    unsigned long dwSize;  // 0x10
    unsigned long dwAlignment;  // 0x14
};

struct _NVAPI_D3D9_DMA_MAP_PARAMS {
    unsigned long dwWidth;  // 0x0
    unsigned long dwHeight;  // 0x4
    unsigned long dwFormat;  // 0x8
    void * pMemory;  // 0x10
    NVDX_ObjectHandle__ * hSysmemSurface;  // 0x18
};

struct _NVAPI_D3D9_DMA_UNMAP_PARAMS {
    NVDX_ObjectHandle__ * hSysmemSurface;  // 0x0
};

struct _NVAPI_D3D9_DMA_EVENT_PARAMS {
    void * hCompletionEvent;  // 0x0
};

struct _NVAPI_D3D9_DMA_TRANSFER_PARAMS {
    _NVAPI_D3D9_DMA_TRANSFER_DIR direction;  // 0x0
    NVDX_ObjectHandle__ * hSysmemSurface;  // 0x8
    tagRECT * pSysmemSurfaceRect;  // 0x10
    NVDX_ObjectHandle__ * hD3D9Surface;  // 0x18
    tagRECT * pD3D9SurfaceRect;  // 0x20
    void * hCompletionEvent;  // 0x28
    _NVAPI_D3D9_DMA_TRANSFER_TYPE transferType;  // 0x30
    unsigned long floatSrcRectFlag : 1;  // 0x34
    unsigned long smoothingLevel : 2;  // 0x34
    unsigned long reserved : 17;  // 0x34
    unsigned long reservedFlagValid : 12;  // 0x34
};

struct _NVAPI_D3D9_DMA_COLOR_MATRIX_PARAMS {
    unsigned long colorMatrixFlags;  // 0x0
    float * colorMatrix;  // 0x8
};

struct _NVAPI_D3D9_DMA_PARAMS {
    unsigned long version;  // 0x0
    unsigned long dwCommand;  // 0x4
    union {
        _NVAPI_D3D9_DMA_DESCRIBE_PARAMS DescribeParams;  // 0x8
        _NVAPI_D3D9_DMA_MAP_PARAMS MapParams;  // 0x8
        _NVAPI_D3D9_DMA_UNMAP_PARAMS UnmapParams;  // 0x8
        _NVAPI_D3D9_DMA_EVENT_PARAMS EventParams;  // 0x8
        _NVAPI_D3D9_DMA_TRANSFER_PARAMS TransferParams;  // 0x8
        _NVAPI_D3D9_DMA_COLOR_MATRIX_PARAMS ColorMatrixParams;  // 0x8
    };
};

enum _NVAPI_D3D9_ENABLE_STEREO_COMMANDS {
    NVAPI_D3D9_ENABLE_STEREO_CMD_CHALLENGE = 1,
    NVAPI_D3D9_ENABLE_STEREO_CMD_RESPONSE,
};

struct _NVAPI_D3D9_ENABLE_STEREO_CHALLENGE_PARAMS {
    unsigned char challenge[16];  // 0x0
};

struct _NVAPI_D3D9_ENABLE_STEREO_RESPONSE_PARAMS {
    NvGUID vendorGUID;  // 0x0
    unsigned char response[20];  // 0x10
};

struct _NVAPI_D3D9_ENABLE_STEREO_PARAMS {
    unsigned long version;  // 0x0
    unsigned long dwCommand;  // 0x4
    union {
        _NVAPI_D3D9_ENABLE_STEREO_CHALLENGE_PARAMS ChallengeParams;  // 0x8
        _NVAPI_D3D9_ENABLE_STEREO_RESPONSE_PARAMS ResponseParams;  // 0x8
    };
};

enum NVAPI_VSYNC_MODE {
    NVAPI_VSYNC_DEFAULT,
    NVAPI_VSYNC_OFF,
    NVAPI_VSYNC_ON,
    NVAPI_VSYNC_ADAPTIVE,
    NVAPI_VSYNC_ADAPTIVE_HALF_REFRESH_RATE,
};

enum _NVVIOOWNERTYPE {
    NVVIOOWNERTYPE_NONE,
    NVVIOOWNERTYPE_APPLICATION,
    NVVIOOWNERTYPE_DESKTOP,
};

enum _NVVIOSIGNALFORMAT {
    NVVIOSIGNALFORMAT_NONE,
    NVVIOSIGNALFORMAT_487I_59_94_SMPTE259_NTSC,
    NVVIOSIGNALFORMAT_576I_50_00_SMPTE259_PAL,
    NVVIOSIGNALFORMAT_1035I_60_00_SMPTE260,
    NVVIOSIGNALFORMAT_1035I_59_94_SMPTE260,
    NVVIOSIGNALFORMAT_1080I_50_00_SMPTE295,
    NVVIOSIGNALFORMAT_1080I_60_00_SMPTE274,
    NVVIOSIGNALFORMAT_1080I_59_94_SMPTE274,
    NVVIOSIGNALFORMAT_1080I_50_00_SMPTE274,
    NVVIOSIGNALFORMAT_1080P_30_00_SMPTE274,
    NVVIOSIGNALFORMAT_1080P_29_97_SMPTE274,
    NVVIOSIGNALFORMAT_1080P_25_00_SMPTE274,
    NVVIOSIGNALFORMAT_1080P_24_00_SMPTE274,
    NVVIOSIGNALFORMAT_1080P_23_976_SMPTE274,
    NVVIOSIGNALFORMAT_720P_60_00_SMPTE296,
    NVVIOSIGNALFORMAT_720P_59_94_SMPTE296,
    NVVIOSIGNALFORMAT_720P_50_00_SMPTE296,
    NVVIOSIGNALFORMAT_1080I_48_00_SMPTE274,
    NVVIOSIGNALFORMAT_1080I_47_96_SMPTE274,
    NVVIOSIGNALFORMAT_720P_30_00_SMPTE296,
    NVVIOSIGNALFORMAT_720P_29_97_SMPTE296,
    NVVIOSIGNALFORMAT_720P_25_00_SMPTE296,
    NVVIOSIGNALFORMAT_720P_24_00_SMPTE296,
    NVVIOSIGNALFORMAT_720P_23_98_SMPTE296,
    NVVIOSIGNALFORMAT_2048P_30_00_SMPTE372,
    NVVIOSIGNALFORMAT_2048P_29_97_SMPTE372,
    NVVIOSIGNALFORMAT_2048I_60_00_SMPTE372,
    NVVIOSIGNALFORMAT_2048I_59_94_SMPTE372,
    NVVIOSIGNALFORMAT_2048P_25_00_SMPTE372,
    NVVIOSIGNALFORMAT_2048I_50_00_SMPTE372,
    NVVIOSIGNALFORMAT_2048P_24_00_SMPTE372,
    NVVIOSIGNALFORMAT_2048P_23_98_SMPTE372,
    NVVIOSIGNALFORMAT_2048I_48_00_SMPTE372,
    NVVIOSIGNALFORMAT_2048I_47_96_SMPTE372,
    NVVIOSIGNALFORMAT_1080PSF_25_00_SMPTE274,
    NVVIOSIGNALFORMAT_1080PSF_29_97_SMPTE274,
    NVVIOSIGNALFORMAT_1080PSF_30_00_SMPTE274,
    NVVIOSIGNALFORMAT_1080PSF_24_00_SMPTE274,
    NVVIOSIGNALFORMAT_1080PSF_23_98_SMPTE274,
    NVVIOSIGNALFORMAT_1080P_50_00_SMPTE274_3G_LEVEL_A,
    NVVIOSIGNALFORMAT_1080P_59_94_SMPTE274_3G_LEVEL_A,
    NVVIOSIGNALFORMAT_1080P_60_00_SMPTE274_3G_LEVEL_A,
    NVVIOSIGNALFORMAT_1080P_60_00_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080I_60_00_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_2048I_60_00_SMPTE372_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080P_50_00_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080I_50_00_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_2048I_50_00_SMPTE372_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080P_30_00_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_2048P_30_00_SMPTE372_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080P_25_00_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_2048P_25_00_SMPTE372_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080P_24_00_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_2048P_24_00_SMPTE372_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080I_48_00_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_2048I_48_00_SMPTE372_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080P_59_94_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080I_59_94_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_2048I_59_94_SMPTE372_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080P_29_97_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_2048P_29_97_SMPTE372_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080P_23_98_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_2048P_23_98_SMPTE372_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_1080I_47_96_SMPTE274_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_2048I_47_96_SMPTE372_3G_LEVEL_B,
    NVVIOSIGNALFORMAT_END,
};

enum _NVVIOVIDEOSTANDARD {
    NVVIOVIDEOSTANDARD_SMPTE259,
    NVVIOVIDEOSTANDARD_SMPTE260,
    NVVIOVIDEOSTANDARD_SMPTE274,
    NVVIOVIDEOSTANDARD_SMPTE295,
    NVVIOVIDEOSTANDARD_SMPTE296,
    NVVIOVIDEOSTANDARD_SMPTE372,
};

enum _NVVIOVIDEOTYPE {
    NVVIOVIDEOTYPE_SD,
    NVVIOVIDEOTYPE_HD,
};

enum _NVVIOINTERLACEMODE {
    NVVIOINTERLACEMODE_PROGRESSIVE,
    NVVIOINTERLACEMODE_INTERLACE,
    NVVIOINTERLACEMODE_PSF,
};

enum _NVVIODATAFORMAT {
    NVVIODATAFORMAT_UNKNOWN = -1,
    NVVIODATAFORMAT_R8G8B8_TO_YCRCB444,
    NVVIODATAFORMAT_R8G8B8A8_TO_YCRCBA4444,
    NVVIODATAFORMAT_R8G8B8Z10_TO_YCRCBZ4444,
    NVVIODATAFORMAT_R8G8B8_TO_YCRCB422,
    NVVIODATAFORMAT_R8G8B8A8_TO_YCRCBA4224,
    NVVIODATAFORMAT_R8G8B8Z10_TO_YCRCBZ4224,
    NVVIODATAFORMAT_X8X8X8_444_PASSTHRU,
    NVVIODATAFORMAT_X8X8X8A8_4444_PASSTHRU,
    NVVIODATAFORMAT_X8X8X8Z10_4444_PASSTHRU,
    NVVIODATAFORMAT_X10X10X10_444_PASSTHRU,
    NVVIODATAFORMAT_X10X8X8_444_PASSTHRU,
    NVVIODATAFORMAT_X10X8X8A10_4444_PASSTHRU,
    NVVIODATAFORMAT_X10X8X8Z10_4444_PASSTHRU,
    NVVIODATAFORMAT_DUAL_R8G8B8_TO_DUAL_YCRCB422,
    NVVIODATAFORMAT_DUAL_X8X8X8_TO_DUAL_422_PASSTHRU,
    NVVIODATAFORMAT_R10G10B10_TO_YCRCB422,
    NVVIODATAFORMAT_R10G10B10_TO_YCRCB444,
    NVVIODATAFORMAT_X12X12X12_444_PASSTHRU,
    NVVIODATAFORMAT_X12X12X12_422_PASSTHRU,
    NVVIODATAFORMAT_Y10CR10CB10_TO_YCRCB422,
    NVVIODATAFORMAT_Y8CR8CB8_TO_YCRCB422,
    NVVIODATAFORMAT_Y10CR8CB8A10_TO_YCRCBA4224,
    NVVIODATAFORMAT_R10G10B10_TO_RGB444,
    NVVIODATAFORMAT_R12G12B12_TO_YCRCB444,
    NVVIODATAFORMAT_R12G12B12_TO_YCRCB422,
};

enum _NVVIOOUTPUTAREA {
    NVVIOOUTPUTAREA_FULLSIZE,
    NVVIOOUTPUTAREA_SAFEACTION,
    NVVIOOUTPUTAREA_SAFETITLE,
};

enum _NVVIOSYNCSOURCE {
    NVVIOSYNCSOURCE_SDISYNC,
    NVVIOSYNCSOURCE_COMPSYNC,
};

enum _NVVIOCOMPSYNCTYPE {
    NVVIOCOMPSYNCTYPE_AUTO,
    NVVIOCOMPSYNCTYPE_BILEVEL,
    NVVIOCOMPSYNCTYPE_TRILEVEL,
};

enum _NVVIOINPUTOUTPUTSTATUS {
    NVINPUTOUTPUTSTATUS_OFF,
    NVINPUTOUTPUTSTATUS_ERROR,
    NVINPUTOUTPUTSTATUS_SDI_SD,
    NVINPUTOUTPUTSTATUS_SDI_HD,
};

enum _NVVIOSYNCSTATUS {
    NVVIOSYNCSTATUS_OFF,
    NVVIOSYNCSTATUS_ERROR,
    NVVIOSYNCSTATUS_SYNCLOSS,
    NVVIOSYNCSTATUS_COMPOSITE,
    NVVIOSYNCSTATUS_SDI_SD,
    NVVIOSYNCSTATUS_SDI_HD,
};

enum _NVVIOCAPTURESTATUS {
    NVVIOSTATUS_STOPPED,
    NVVIOSTATUS_RUNNING,
    NVVIOSTATUS_ERROR,
};

enum _NVVIOSTATUSTYPE {
    NVVIOSTATUSTYPE_IN,
    NVVIOSTATUSTYPE_OUT,
};

enum _NVVIOCONFIGTYPE {
    NVVIOCONFIGTYPE_IN,
    NVVIOCONFIGTYPE_OUT,
};

enum _NVVIOCOLORSPACE {
    NVVIOCOLORSPACE_UNKNOWN,
    NVVIOCOLORSPACE_YCBCR,
    NVVIOCOLORSPACE_YCBCRA,
    NVVIOCOLORSPACE_YCBCRD,
    NVVIOCOLORSPACE_GBR,
    NVVIOCOLORSPACE_GBRA,
    NVVIOCOLORSPACE_GBRD,
};

enum _NVVIOCOMPONENTSAMPLING {
    NVVIOCOMPONENTSAMPLING_UNKNOWN,
    NVVIOCOMPONENTSAMPLING_4444,
    NVVIOCOMPONENTSAMPLING_4224,
    NVVIOCOMPONENTSAMPLING_444,
    NVVIOCOMPONENTSAMPLING_422,
};

enum _NVVIOBITSPERCOMPONENT {
    NVVIOBITSPERCOMPONENT_UNKNOWN,
    NVVIOBITSPERCOMPONENT_8,
    NVVIOBITSPERCOMPONENT_10,
    NVVIOBITSPERCOMPONENT_12,
};

enum _NVVIOLINKID {
    NVVIOLINKID_UNKNOWN,
    NVVIOLINKID_A,
    NVVIOLINKID_B,
    NVVIOLINKID_C,
    NVVIOLINKID_D,
};

enum _NVVIOANCPARITYCOMPUTATION {
    NVVIOANCPARITYCOMPUTATION_AUTO,
    NVVIOANCPARITYCOMPUTATION_ON,
    NVVIOANCPARITYCOMPUTATION_OFF,
};

struct _NVVIOCAPS {
    unsigned long version;  // 0x0
    char adapterName[4096];  // 0x4
    unsigned long adapterClass;  // 0x1004
    unsigned long adapterCaps;  // 0x1008
    unsigned long dipSwitch;  // 0x100c
    unsigned long dipSwitchReserved;  // 0x1010
    unsigned long boardID;  // 0x1014
    struct {
        unsigned long majorVersion;
        unsigned long minorVersion;
    } driver;
    struct {
        unsigned long majorVersion;
        unsigned long minorVersion;
    } firmWare;
    unsigned long ownerId;  // 0x1028
    _NVVIOOWNERTYPE ownerType;  // 0x102c
};

struct _NVVIOCHANNELSTATUS {
    unsigned long smpte352;  // 0x0
    _NVVIOSIGNALFORMAT signalFormat;  // 0x4
    _NVVIOBITSPERCOMPONENT bitsPerComponent;  // 0x8
    _NVVIOCOMPONENTSAMPLING samplingFormat;  // 0xc
    _NVVIOCOLORSPACE colorSpace;  // 0x10
    _NVVIOLINKID linkID;  // 0x14
};

struct _NVVIOINPUTSTATUS {
    _NVVIOCHANNELSTATUS vidIn[4][2];  // 0x0
    _NVVIOCAPTURESTATUS captureStatus;  // 0xc0
};

struct _NVVIOOUTPUTSTATUS {
    _NVVIOINPUTOUTPUTSTATUS vid1Out;  // 0x0
    _NVVIOINPUTOUTPUTSTATUS vid2Out;  // 0x4
    _NVVIOSYNCSTATUS sdiSyncIn;  // 0x8
    _NVVIOSYNCSTATUS compSyncIn;  // 0xc
    unsigned long syncEnable;  // 0x10
    _NVVIOSYNCSOURCE syncSource;  // 0x14
    _NVVIOSIGNALFORMAT syncFormat;  // 0x18
    unsigned long frameLockEnable;  // 0x1c
    unsigned long outputVideoLocked;  // 0x20
    unsigned long dataIntegrityCheckErrorCount;  // 0x24
    unsigned long dataIntegrityCheckEnabled;  // 0x28
    unsigned long dataIntegrityCheckFailed;  // 0x2c
    unsigned long uSyncSourceLocked;  // 0x30
    unsigned long uPowerOn;  // 0x34
};

struct _NVVIOSTATUS {
    unsigned long version;  // 0x0
    _NVVIOSTATUSTYPE nvvioStatusType;  // 0x4
    union {
        _NVVIOINPUTSTATUS inStatus;
        _NVVIOOUTPUTSTATUS outStatus;
    } vioStatus;
};

struct _NVVIOOUTPUTREGION {
    unsigned long x;  // 0x0
    unsigned long y;  // 0x4
    unsigned long width;  // 0x8
    unsigned long height;  // 0xc
};

struct _NVVIOGAMMARAMP8 {
    unsigned short uRed[256];  // 0x0
    unsigned short uGreen[256];  // 0x200
    unsigned short uBlue[256];  // 0x400
};

struct _NVVIOGAMMARAMP10 {
    unsigned short uRed[1024];  // 0x0
    unsigned short uGreen[1024];  // 0x800
    unsigned short uBlue[1024];  // 0x1000
};

struct _NVVIOSYNCDELAY {
    unsigned long version;  // 0x0
    unsigned long horizontalDelay;  // 0x4
    unsigned long verticalDelay;  // 0x8
};

struct _NVVIOVIDEOMODE {
    unsigned long horizontalPixels;  // 0x0
    unsigned long verticalLines;  // 0x4
    float fFrameRate;  // 0x8
    _NVVIOINTERLACEMODE interlaceMode;  // 0xc
    _NVVIOVIDEOSTANDARD videoStandard;  // 0x10
    _NVVIOVIDEOTYPE videoType;  // 0x14
};

struct _NVVIOSIGNALFORMATDETAIL {
    _NVVIOSIGNALFORMAT signalFormat;  // 0x0
    _NVVIOVIDEOMODE videoMode;  // 0x4
};

struct _NVVIODATAFORMATDETAIL {
    _NVVIODATAFORMAT dataFormat;  // 0x0
    unsigned long vioCaps;  // 0x4
};

struct _NVVIOCOLORCONVERSION {
    unsigned long version;  // 0x0
    float colorMatrix[3][3];  // 0x4
    float colorOffset[3];  // 0x28
    float colorScale[3];  // 0x34
    unsigned long compositeSafe;  // 0x40
};

struct _NVVIOGAMMACORRECTION {
    unsigned long version;  // 0x0
    unsigned long vioGammaCorrectionType;  // 0x4
    union {
        _NVVIOGAMMARAMP8 gammaRamp8;
        _NVVIOGAMMARAMP10 gammaRamp10;
    } gammaRamp;
    float fGammaValueR;  // 0x1808
    float fGammaValueG;  // 0x180c
    float fGammaValueB;  // 0x1810
};

struct _NVVIOCOMPOSITERANGE {
    unsigned long uRange;  // 0x0
    unsigned long uEnabled;  // 0x4
    unsigned long uMin;  // 0x8
    unsigned long uMax;  // 0xc
};

struct _NVVIOOUTPUTCONFIG_V1 {
    _NVVIOSIGNALFORMAT signalFormat;  // 0x0
    _NVVIODATAFORMAT dataFormat;  // 0x4
    _NVVIOOUTPUTREGION outputRegion;  // 0x8
    _NVVIOOUTPUTAREA outputArea;  // 0x18
    _NVVIOCOLORCONVERSION colorConversion;  // 0x1c
    _NVVIOGAMMACORRECTION gammaCorrection;  // 0x60
    unsigned long syncEnable;  // 0x1874
    _NVVIOSYNCSOURCE syncSource;  // 0x1878
    _NVVIOSYNCDELAY syncDelay;  // 0x187c
    _NVVIOCOMPSYNCTYPE compositeSyncType;  // 0x1888
    unsigned long frameLockEnable;  // 0x188c
    unsigned long psfSignalFormat;  // 0x1890
    unsigned long enable422Filter;  // 0x1894
    unsigned long compositeTerminate;  // 0x1898
    unsigned long enableDataIntegrityCheck;  // 0x189c
    unsigned long cscOverride;  // 0x18a0
    unsigned long flipQueueLength;  // 0x18a4
    unsigned long enableANCTimeCodeGeneration;  // 0x18a8
    unsigned long enableComposite;  // 0x18ac
    unsigned long enableAlphaKeyComposite;  // 0x18b0
    _NVVIOCOMPOSITERANGE compRange;  // 0x18b4
    unsigned char reservedData[256];  // 0x18c4
    unsigned long enableFullColorRange;  // 0x19c4
    unsigned long enableRGBData;  // 0x19c8
};

struct _NVVIOOUTPUTCONFIG_V2 {
    _NVVIOSIGNALFORMAT signalFormat;  // 0x0
    _NVVIODATAFORMAT dataFormat;  // 0x4
    _NVVIOOUTPUTREGION outputRegion;  // 0x8
    _NVVIOOUTPUTAREA outputArea;  // 0x18
    _NVVIOCOLORCONVERSION colorConversion;  // 0x1c
    _NVVIOGAMMACORRECTION gammaCorrection;  // 0x60
    unsigned long syncEnable;  // 0x1874
    _NVVIOSYNCSOURCE syncSource;  // 0x1878
    _NVVIOSYNCDELAY syncDelay;  // 0x187c
    _NVVIOCOMPSYNCTYPE compositeSyncType;  // 0x1888
    unsigned long frameLockEnable;  // 0x188c
    unsigned long psfSignalFormat;  // 0x1890
    unsigned long enable422Filter;  // 0x1894
    unsigned long compositeTerminate;  // 0x1898
    unsigned long enableDataIntegrityCheck;  // 0x189c
    unsigned long cscOverride;  // 0x18a0
    unsigned long flipQueueLength;  // 0x18a4
    unsigned long enableANCTimeCodeGeneration;  // 0x18a8
    unsigned long enableComposite;  // 0x18ac
    unsigned long enableAlphaKeyComposite;  // 0x18b0
    _NVVIOCOMPOSITERANGE compRange;  // 0x18b4
    unsigned char reservedData[256];  // 0x18c4
    unsigned long enableFullColorRange;  // 0x19c4
    unsigned long enableRGBData;  // 0x19c8
    _NVVIOANCPARITYCOMPUTATION ancParityComputation;  // 0x19cc
};

struct _NVVIOOUTPUTCONFIG_V3 {
    _NVVIOSIGNALFORMAT signalFormat;  // 0x0
    _NVVIODATAFORMAT dataFormat;  // 0x4
    _NVVIOOUTPUTREGION outputRegion;  // 0x8
    _NVVIOOUTPUTAREA outputArea;  // 0x18
    _NVVIOCOLORCONVERSION colorConversion;  // 0x1c
    _NVVIOGAMMACORRECTION gammaCorrection;  // 0x60
    unsigned long syncEnable;  // 0x1874
    _NVVIOSYNCSOURCE syncSource;  // 0x1878
    _NVVIOSYNCDELAY syncDelay;  // 0x187c
    _NVVIOCOMPSYNCTYPE compositeSyncType;  // 0x1888
    unsigned long frameLockEnable;  // 0x188c
    unsigned long psfSignalFormat;  // 0x1890
    unsigned long enable422Filter;  // 0x1894
    unsigned long compositeTerminate;  // 0x1898
    unsigned long enableDataIntegrityCheck;  // 0x189c
    unsigned long cscOverride;  // 0x18a0
    unsigned long flipQueueLength;  // 0x18a4
    unsigned long enableANCTimeCodeGeneration;  // 0x18a8
    unsigned long enableComposite;  // 0x18ac
    unsigned long enableAlphaKeyComposite;  // 0x18b0
    _NVVIOCOMPOSITERANGE compRange;  // 0x18b4
    unsigned char reservedData[256];  // 0x18c4
    unsigned long enableFullColorRange;  // 0x19c4
    unsigned long enableRGBData;  // 0x19c8
    _NVVIOANCPARITYCOMPUTATION ancParityComputation;  // 0x19cc
    unsigned long enableAudioBlanking;  // 0x19d0
};

struct _NVVIOSTREAM {
    char links[16];  // an unnamed type
    unsigned long bitsPerComponent;  // 0x0
    _NVVIOCOMPONENTSAMPLING sampling;  // 0x4
    unsigned long expansionEnable;  // 0x8
    unsigned long numLinks;  // 0xc
};

struct _NVVIOINPUTCONFIG {
    unsigned long numRawCaptureImages;  // 0x0
    _NVVIOSIGNALFORMAT signalFormat;  // 0x4
    unsigned long numStreams;  // 0x8
    _NVVIOSTREAM streams[4];  // 0xc
    unsigned long bTestMode;  // 0x8c
};

struct _NVVIOCONFIG_V1 {
    unsigned long version;  // 0x0
    unsigned long fields;  // 0x4
    _NVVIOCONFIGTYPE nvvioConfigType;  // 0x8
    union {
        _NVVIOINPUTCONFIG inConfig;
        _NVVIOOUTPUTCONFIG_V1 outConfig;
    } vioConfig;
};

struct _NVVIOCONFIG_V2 {
    unsigned long version;  // 0x0
    unsigned long fields;  // 0x4
    _NVVIOCONFIGTYPE nvvioConfigType;  // 0x8
    union {
        _NVVIOINPUTCONFIG inConfig;
        _NVVIOOUTPUTCONFIG_V2 outConfig;
    } vioConfig;
};

struct _NVVIOCONFIG_V3 {
    unsigned long version;  // 0x0
    unsigned long fields;  // 0x4
    _NVVIOCONFIGTYPE nvvioConfigType;  // 0x8
    union {
        _NVVIOINPUTCONFIG inConfig;
        _NVVIOOUTPUTCONFIG_V3 outConfig;
    } vioConfig;
};

struct NVVIOTOPOLOGYTARGET {
    NvPhysicalGpuHandle__ * hPhysicalGpu;  // 0x0
    NvVioHandle__ * hVioHandle;  // 0x8
    unsigned long vioId;  // 0x10
    unsigned long outputId;  // 0x14
};

struct _NV_VIO_TOPOLOGY {
    unsigned long version;  // 0x0
    unsigned long vioTotalDeviceCount;  // 0x4
    NVVIOTOPOLOGYTARGET vioTarget[8];  // 0x8
};

enum _NVVIOPCILINKRATE {
    NVVIOPCILINKRATE_UNKNOWN,
    NVVIOPCILINKRATE_GEN1,
    NVVIOPCILINKRATE_GEN2,
    NVVIOPCILINKRATE_GEN3,
};

enum _NVVIOPCILINKWIDTH {
    NVVIOPCILINKWIDTH_UNKNOWN,
    NVVIOPCILINKWIDTH_x1,
    NVVIOPCILINKWIDTH_x2,
    NVVIOPCILINKWIDTH_x4 = 4,
    NVVIOPCILINKWIDTH_x8 = 8,
    NVVIOPCILINKWIDTH_x16 = 16,
};

struct _NVVIOPCIINFO {
    unsigned long version;  // 0x0
    unsigned long pciDeviceId;  // 0x4
    unsigned long pciSubSystemId;  // 0x8
    unsigned long pciRevisionId;  // 0xc
    unsigned long pciDomain;  // 0x10
    unsigned long pciBus;  // 0x14
    unsigned long pciSlot;  // 0x18
    _NVVIOPCILINKWIDTH pciLinkWidth;  // 0x1c
    _NVVIOPCILINKRATE pciLinkRate;  // 0x20
};

enum _NV_StereoRegistryProfileType {
    NVAPI_STEREO_DEFAULT_REGISTRY_PROFILE,
    NVAPI_STEREO_DX9_REGISTRY_PROFILE,
    NVAPI_STEREO_DX10_REGISTRY_PROFILE,
};

enum _NV_StereoRegistryID {
    NVAPI_CONVERGENCE_ID,
    NVAPI_FRUSTUM_ADJUST_MODE_ID,
};

struct _NVAPI_STEREO_CAPS {
    unsigned long version;  // 0x0
    unsigned long supportsWindowedModeOff : 1;  // 0x4
    unsigned long supportsWindowedModeAutomatic : 1;  // 0x4
    unsigned long supportsWindowedModePersistent : 1;  // 0x4
    unsigned long reserved : 29;  // 0x4
    unsigned long reserved2[3];  // 0x8
};

enum _NV_FrustumAdjustMode {
    NVAPI_NO_FRUSTUM_ADJUST,
    NVAPI_FRUSTUM_STRETCH,
    NVAPI_FRUSTUM_CLEAR_EDGES,
};

enum _NVAPI_STEREO_INIT_ACTIVATION_FLAGS {
    NVAPI_STEREO_INIT_ACTIVATION_IMMEDIATE,
    NVAPI_STEREO_INIT_ACTIVATION_DELAYED,
};

enum _NV_StereoActiveEye {
    NVAPI_STEREO_EYE_RIGHT = 1,
    NVAPI_STEREO_EYE_LEFT,
    NVAPI_STEREO_EYE_MONO,
};

enum _NV_StereoDriverMode {
    NVAPI_STEREO_DRIVER_MODE_AUTOMATIC,
    NVAPI_STEREO_DRIVER_MODE_DIRECT = 2,
};

enum _NVAPI_STEREO_HANDSHAKE_COMMANDS {
    NVAPI_STEREO_HANDSHAKE_CMD_CHALLENGE = 1,
    NVAPI_STEREO_HANDSHAKE_CMD_RESPONSE,
};

struct _NVAPI_STEREO_HANDSHAKE_CHALLENGE_PARAMS {
    unsigned char challenge[16];  // 0x0
};

struct _NVAPI_STEREO_HANDSHAKE_RESPONSE_PARAMS {
    NvGUID vendorGUID;  // 0x0
    unsigned char response[20];  // 0x10
    unsigned long flags;  // 0x24
};

struct _NVAPI_STEREO_HANDSHAKE_PARAMS {
    unsigned long version;  // 0x0
    unsigned long dwCommand;  // 0x4
    union {
        _NVAPI_STEREO_HANDSHAKE_CHALLENGE_PARAMS ChallengeParams;  // 0x8
        _NVAPI_STEREO_HANDSHAKE_RESPONSE_PARAMS ResponseParams;  // 0x8
    };
};

enum _NVAPI_STEREO_SURFACECREATEMODE {
    NVAPI_STEREO_SURFACECREATEMODE_AUTO,
    NVAPI_STEREO_SURFACECREATEMODE_FORCESTEREO,
    NVAPI_STEREO_SURFACECREATEMODE_FORCEMONO,
};

enum _NV_StereoSwapChainMode {
    NVAPI_STEREO_SWAPCHAIN_DEFAULT,
    NVAPI_STEREO_SWAPCHAIN_STEREO,
    NVAPI_STEREO_SWAPCHAIN_MONO,
};

struct _NVAPI_FRAME_RATE_NOTIFY_INFO {
    unsigned long version;  // 0x0
    unsigned __int64 hWnd;  // 0x8
    unsigned long bEnable : 1;  // 0x10
    unsigned long bReserved : 31;  // 0x10
};

struct _NV_VIDEO_STEREO_INFO {
    unsigned long dwVersion;  // 0x0
    _NV_STEREO_VIDEO_FORMAT eFormat;  // 0x4
    int sViewOffset;  // 0x8
    unsigned long bStereoEnable : 1;  // 0xc
};

struct _NV_CONTENT_KEY_HEADER {
    unsigned char version;  // 0x0
    unsigned char contentKeyHeaderLength;  // 0x1
    unsigned char flags;  // 0x2
    unsigned char counterWrapAround;  // 0x3
    unsigned char iv[16];  // 0x4
    unsigned char key[16];  // 0x14
};

struct NvDRSSessionHandle__ {
    int unused;  // 0x0
};

struct NvDRSProfileHandle__ {
    int unused;  // 0x0
};

enum _NVDRS_SETTING_TYPE {
    NVDRS_DWORD_TYPE,
    NVDRS_BINARY_TYPE,
    NVDRS_STRING_TYPE,
    NVDRS_WSTRING_TYPE,
};

enum _NVDRS_SETTING_LOCATION {
    NVDRS_CURRENT_PROFILE_LOCATION,
    NVDRS_GLOBAL_PROFILE_LOCATION,
    NVDRS_BASE_PROFILE_LOCATION,
    NVDRS_DEFAULT_PROFILE_LOCATION,
};

struct _NVDRS_GPU_SUPPORT {
    unsigned long geforce : 1;  // 0x0
    unsigned long quadro : 1;  // 0x0
    unsigned long nvs : 1;  // 0x0
    unsigned long reserved4 : 1;  // 0x0
    unsigned long reserved5 : 1;  // 0x0
    unsigned long reserved6 : 1;  // 0x0
    unsigned long reserved7 : 1;  // 0x0
    unsigned long reserved8 : 1;  // 0x0
    unsigned long reserved9 : 1;  // 0x0
    unsigned long reserved10 : 1;  // 0x0
    unsigned long reserved11 : 1;  // 0x0
    unsigned long reserved12 : 1;  // 0x0
    unsigned long reserved13 : 1;  // 0x0
    unsigned long reserved14 : 1;  // 0x0
    unsigned long reserved15 : 1;  // 0x0
    unsigned long reserved16 : 1;  // 0x0
    unsigned long reserved17 : 1;  // 0x0
    unsigned long reserved18 : 1;  // 0x0
    unsigned long reserved19 : 1;  // 0x0
    unsigned long reserved20 : 1;  // 0x0
    unsigned long reserved21 : 1;  // 0x0
    unsigned long reserved22 : 1;  // 0x0
    unsigned long reserved23 : 1;  // 0x0
    unsigned long reserved24 : 1;  // 0x0
    unsigned long reserved25 : 1;  // 0x0
    unsigned long reserved26 : 1;  // 0x0
    unsigned long reserved27 : 1;  // 0x0
    unsigned long reserved28 : 1;  // 0x0
    unsigned long reserved29 : 1;  // 0x0
    unsigned long reserved30 : 1;  // 0x0
    unsigned long reserved31 : 1;  // 0x0
    unsigned long reserved32 : 1;  // 0x0
};

struct _NVDRS_BINARY_SETTING {
    unsigned long valueLength;  // 0x0
    unsigned char valueData[4096];  // 0x4
};

struct _NVDRS_SETTING_VALUES {
    char settingValues[410000];  // an unnamed type
    unsigned long version;  // 0x0
    unsigned long numSettingValues;  // 0x4
    _NVDRS_SETTING_TYPE settingType;  // 0x8
    union {
        unsigned long u32DefaultValue;  // 0xc
        _NVDRS_BINARY_SETTING binaryDefaultValue;  // 0xc
        unsigned short wszDefaultValue[2048];  // 0xc
    };
};

struct _NVDRS_SETTING_V1 {
    unsigned long version;  // 0x0
    unsigned short settingName[2048];  // 0x4
    unsigned long settingId;  // 0x1004
    _NVDRS_SETTING_TYPE settingType;  // 0x1008
    _NVDRS_SETTING_LOCATION settingLocation;  // 0x100c
    unsigned long isCurrentPredefined;  // 0x1010
    unsigned long isPredefinedValid;  // 0x1014
    union {
        unsigned long u32PredefinedValue;  // 0x1018
        _NVDRS_BINARY_SETTING binaryPredefinedValue;  // 0x1018
        unsigned short wszPredefinedValue[2048];  // 0x1018
    };
    union {
        unsigned long u32CurrentValue;  // 0x201c
        _NVDRS_BINARY_SETTING binaryCurrentValue;  // 0x201c
        unsigned short wszCurrentValue[2048];  // 0x201c
    };
};

struct _NVDRS_APPLICATION_V1 {
    unsigned long version;  // 0x0
    unsigned long isPredefined;  // 0x4
    unsigned short appName[2048];  // 0x8
    unsigned short userFriendlyName[2048];  // 0x1008
    unsigned short launcher[2048];  // 0x2008
};

struct _NVDRS_APPLICATION_V2 {
    unsigned long version;  // 0x0
    unsigned long isPredefined;  // 0x4
    unsigned short appName[2048];  // 0x8
    unsigned short userFriendlyName[2048];  // 0x1008
    unsigned short launcher[2048];  // 0x2008
    unsigned short fileInFolder[2048];  // 0x3008
};

struct _NVDRS_APPLICATION_V3 {
    unsigned long version;  // 0x0
    unsigned long isPredefined;  // 0x4
    unsigned short appName[2048];  // 0x8
    unsigned short userFriendlyName[2048];  // 0x1008
    unsigned short launcher[2048];  // 0x2008
    unsigned short fileInFolder[2048];  // 0x3008
    unsigned long isMetro : 1;  // 0x4008
    unsigned long reserved : 31;  // 0x4008
};

struct _NVDRS_PROFILE_V1 {
    unsigned long version;  // 0x0
    unsigned short profileName[2048];  // 0x4
    _NVDRS_GPU_SUPPORT gpuSupport;  // 0x1004
    unsigned long isPredefined;  // 0x1008
    unsigned long numOfApps;  // 0x100c
    unsigned long numOfSettings;  // 0x1010
};

enum _NV_FEATURE_ID {
    NV_FEATURE_ID_SGM_CLOCK_LOCK,
    NV_FEATURE_ID_PAN_SCAN_STATE,
    NV_FEATURE_ID_VRR_STATE,
    NV_FEATURE_ID_CONSISTENT_PERF,
    NV_FEATURE_ID_HYPER_SAMPLING,
    NV_FEATURE_ID_GC6_NOTIFY_STATE_CHANGE,
    NV_FEATURE_ID_DIRECTMODE,
};

enum _NV_FEATURE_ID_VALUE {
    NV_FEATURE_ID_OFF,
    NV_FEATURE_ID_ON,
};

struct _NV_SYS_FEATURE_DATA_V1 {
    unsigned long version;  // 0x0
    _NV_FEATURE_ID featureId;  // 0x4
    _NV_FEATURE_ID_VALUE featureIdValue;  // 0x8
    union {
        NvPhysicalGpuHandle__ * hPhysicalGpu;  // 0x10
        unsigned long displayId;  // 0x10
    };
};

struct _NV_SYS_FEATURE_DATA_V2 {
    unsigned long version;  // 0x0
    _NV_FEATURE_ID featureId;  // 0x4
    _NV_FEATURE_ID_VALUE featureIdValue;  // 0x8
    union {
        NvPhysicalGpuHandle__ * hPhysicalGpu;  // 0x10
        unsigned long displayId;  // 0x10
    };
    unsigned long problemFlags;  // 0x18
};

struct NV_CHIPSET_INFO_v4 {
    unsigned long version;  // 0x0
    unsigned long vendorId;  // 0x4
    unsigned long deviceId;  // 0x8
    char szVendorName[64];  // 0xc
    char szChipsetName[64];  // 0x4c
    unsigned long flags;  // 0x8c
    unsigned long subSysVendorId;  // 0x90
    unsigned long subSysDeviceId;  // 0x94
    char szSubSysVendorName[64];  // 0x98
    unsigned long HBvendorId;  // 0xd8
    unsigned long HBdeviceId;  // 0xdc
    unsigned long HBsubSysVendorId;  // 0xe0
    unsigned long HBsubSysDeviceId;  // 0xe4
};

struct NV_CHIPSET_INFO_v3 {
    unsigned long version;  // 0x0
    unsigned long vendorId;  // 0x4
    unsigned long deviceId;  // 0x8
    char szVendorName[64];  // 0xc
    char szChipsetName[64];  // 0x4c
    unsigned long flags;  // 0x8c
    unsigned long subSysVendorId;  // 0x90
    unsigned long subSysDeviceId;  // 0x94
    char szSubSysVendorName[64];  // 0x98
};

enum NV_CHIPSET_INFO_FLAGS {
    NV_CHIPSET_INFO_HYBRID = 1,
};

struct NV_CHIPSET_INFO_v2 {
    unsigned long version;  // 0x0
    unsigned long vendorId;  // 0x4
    unsigned long deviceId;  // 0x8
    char szVendorName[64];  // 0xc
    char szChipsetName[64];  // 0x4c
    unsigned long flags;  // 0x8c
};

struct NV_CHIPSET_INFO_v1 {
    unsigned long version;  // 0x0
    unsigned long vendorId;  // 0x4
    unsigned long deviceId;  // 0x8
    char szVendorName[64];  // 0xc
    char szChipsetName[64];  // 0x4c
};

struct NV_LID_DOCK_PARAMS {
    unsigned long version;  // 0x0
    unsigned long currentLidState;  // 0x4
    unsigned long currentDockState;  // 0x8
    unsigned long currentLidPolicy;  // 0xc
    unsigned long currentDockPolicy;  // 0x10
    unsigned long forcedLidMechanismPresent;  // 0x14
    unsigned long forcedDockMechanismPresent;  // 0x18
};

enum _NVAPI_VENTURA_STATE {
    NVAPI_VENTURA_STATE_UNSUPPORTED,
    NVAPI_VENTURA_STATE_DISABLED,
    NVAPI_VENTURA_STATE_ENABLED,
};

enum _NVAPI_VENTURA_DEVICE {
    NVAPI_VENTURA_DEVICE_SYSTEM,
    NVAPI_VENTURA_DEVICE_CPU_0,
    NVAPI_VENTURA_DEVICE_GPU_0,
};
