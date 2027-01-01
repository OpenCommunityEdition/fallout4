#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <hidsdi.h>

// @f4 0x141b37a80
// ?_libpadDisconnect@@YAHH@Z
namespace f4m_141b37a90 {
char HidD_GetPreparsedData_f(void* deviceHandle, void** preparsedData);
int HidP_GetCaps_f(void* preparsedData, void* capabilities);
void HidD_FreePreparsedData_f(void* preparsedData);
char HidD_SetFeature_f(void* deviceHandle, void* report, int reportSize);
void memset_f(void* destination, int value, size_t count);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

extern void (*DAT_145b67280)(void*);
extern void* (*DAT_145b67288)(size_t);

struct PadEntry
{
    void* device;
    int index;
    uint8_t reserved00c[4];
    void* handle;
    uint8_t reserved018[0x10];
    uint8_t disconnectFlag;
    uint8_t reserved029[0x1bf];
};

extern PadEntry DAT_145b65d60[];
extern PadEntry DAT_145b66ca0;

// src: PDB 1.10.155
int _libpadDisconnect(int index)
{
    PadEntry* entries = DAT_145b65d60;
    PadEntry* entry = entries;
    void* handle;
    bool foundHandle = false;
    do
    {
        if (entry->device && entry->index == index)
        {
            handle = entry->handle;
            foundHandle = true;
            break;
        }
        ++entry;
    } while ((__int64)entry < (__int64)&DAT_145b66ca0);
    if (!foundHandle)
        handle = nullptr;

    PadEntry* foundScanEntry;
    bool foundScan = false;
    do
    {
        if (entries->device && entries->index == index)
        {
            foundScanEntry = entries;
            foundScan = true;
            break;
        }
        ++entries;
    } while ((__int64)entries < (__int64)&DAT_145b66ca0);
    unsigned char reportByte = foundScan && foundScanEntry->disconnectFlag ? 0xe2 : 0x14;

    if (handle)
    {
        void* preparsedData;
        if (!HidD_GetPreparsedData_f(handle, &preparsedData))
            return 0x8001002b;

        uint8_t capabilities[0x40];
        memset(capabilities, 0, sizeof(capabilities));
        if (HidP_GetCaps_f(preparsedData, capabilities) != 0x110000)
        {
            HidD_FreePreparsedData_f(preparsedData);
            return 0x8001002b;
        }

        unsigned int reportSize = *(unsigned short*)(capabilities + 8);
        if (reportSize >= 0x11)
        {
            size_t featureSize = reportSize;
            uint8_t* buffer = DAT_145b67288 ? (uint8_t*)DAT_145b67288((unsigned int)featureSize) : (uint8_t*)malloc(featureSize);
            if (buffer)
            {
                memset_f(buffer, 0, featureSize);
                buffer[0] = reportByte;
                buffer[1] = 2;

                if (HidD_SetFeature_f(handle, buffer, 0x11))
                {
                    if (DAT_145b67280)
                        DAT_145b67280(buffer);
                    else
                        free(buffer);
                    HidD_FreePreparsedData_f(preparsedData);
                    return 0;
                }

                if (DAT_145b67280)
                    DAT_145b67280(buffer);
                else
                    free(buffer);
                GetLastError();
                HidD_FreePreparsedData_f(preparsedData);
                return 0x8001002b;
            }
            HidD_FreePreparsedData_f(preparsedData);
            return 0x80010004;
        }
        HidD_FreePreparsedData_f(preparsedData);
        return 0x80010028;
    }
    return 0x8001002d;
}
}   // namespace f4m_141b37a90

// @f4 0x141b37e40
// ?_libpadReceiveFeatureReport@@YAHHPEAEG@Z
namespace f4m_141b37e50 {
struct PadDevice {
  void *interfaceData;
  int id;
  void *handle;
  char deviceInfo[0x1d0];
};

struct PreparsedData;
struct HidCaps {
  unsigned short usage, usagePage;
  unsigned short inputReportLength, outputReportLength, featureReportLength;
  unsigned short reserved[17];
  unsigned short linkCollectionNodes, inputButtonCaps, inputValueCaps, inputDataIndices;
  unsigned short outputButtonCaps, outputValueCaps, outputDataIndices;
  unsigned short featureButtonCaps, featureValueCaps, featureDataIndices;
};

extern PadDevice DAT_145b65d60[8];
extern void *(*DAT_145b67288)(size_t);
extern void (*DAT_145b67280)(void *);
extern "C" unsigned char HidD_GetPreparsedData(void *, PreparsedData **);
extern "C" unsigned char HidD_FreePreparsedData(PreparsedData *);
extern "C" long HidP_GetCaps(PreparsedData *, HidCaps *);
extern "C" unsigned char HidD_GetFeature(void *, void *, unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
// hasCrcErrorOnBtHid returns the error flag in the low byte.
extern bool hasCrcErrorOnBtHid_f(unsigned char reportID, const void *report, unsigned length);

enum ReportStatus {
  reportOk = 0,
  invalidDevice = int(0x8001002d),
  reportFailed = int(0x8001002b),
  lengthExceeded = int(0x80010028),
  insufficientMemory = int(0x80010004)
};

// src: PDB 1.10.155
int _libpadReceiveFeatureReport(int deviceID, unsigned char *report, unsigned short length) {
  void *handle = 0;
  for (int i = 0; i < 8; ++i) {
    const PadDevice& device = DAT_145b65d60[i];
    if (device.interfaceData && device.id == deviceID) {
      handle = device.handle;
      break;
    }
  }

  int status;
  if (handle) {
    PreparsedData *data;
    if (HidD_GetPreparsedData(handle, &data)) {
      HidCaps caps;
      memset(&caps, 0, sizeof(caps));
      if (HidP_GetCaps(data, &caps) != 0x110000) {
        HidD_FreePreparsedData(data);
        return reportFailed;
      }
      const unsigned featureLength = caps.featureReportLength;
      const size_t reportLength = featureLength;
      const unsigned long requested = length;
      if (featureLength >= requested) {
        void *buffer = DAT_145b67288 ? DAT_145b67288(reportLength) : malloc(reportLength);
        if (buffer) {
          bool checkCrc;
          if (featureLength > 64u)
            checkCrc = true;
          else
            checkCrc = false;

          memset(buffer, 0, reportLength);
          memcpy(buffer, report, length);
          status = HidD_GetFeature(handle, buffer, requested) ? reportOk : reportFailed;
          GetLastError();
          if (!status) {
            if (checkCrc && hasCrcErrorOnBtHid_f(0xa3, buffer, requested))
              status = reportFailed;
            else {
              memset(report, 0, length);
              memcpy(report, buffer, length);
            }
          }
          if (DAT_145b67280)
            DAT_145b67280(buffer);
          else
            free(buffer);
        } else {
          status = insufficientMemory;
        }
      } else {
        status = lengthExceeded;
      }
      HidD_FreePreparsedData(data);
    } else {
      status = reportFailed;
    }
  } else {
    status = invalidDevice;
  }
  return status;
}
}   // namespace f4m_141b37e50

// @f4 0x141b38070
// ?_libpadSendFeatureReport@@YAHHPEAEG@Z
namespace f4m_141b38080 {
extern "C" {
}

// src: reasoned names from the pad lookup and HID handle use.
struct PadRecordPrefix
{
    const void* context;
    uint32_t padId;
    HANDLE hidDevice;
};

extern unsigned char DAT_145b65d60[];
extern unsigned char DAT_145b66ca0[];
extern void* (*DAT_145b67288)(size_t);
extern void (*DAT_145b67280)(void*);
extern uint32_t getCrc32OnBtHid(unsigned char prefix, const unsigned char* report, int length);

// src: reasoned name from the pad lookup and HID feature report call.
unsigned int libpadSendFeatureReport(uint32_t padId, const unsigned char* report, unsigned short length)
{
    const unsigned char* cursor = DAT_145b65d60;
    // Q14: Keep the table bound in the signed address comparison.
    const intptr_t end = reinterpret_cast<intptr_t>(DAT_145b66ca0);
    HANDLE device = NULL;
    do
    {
        const PadRecordPrefix& entry = *reinterpret_cast<const PadRecordPrefix*>(cursor);
        if (entry.context && entry.padId == padId)
        {
            device = entry.hidDevice;
            break;
        }
        cursor += 0x1e8;
    } while (reinterpret_cast<intptr_t>(cursor) < end);

    unsigned int result;
    if (!device)
        result = 0x8001002d;
    else
    {
        PHIDP_PREPARSED_DATA preparsed;
        if (HidD_GetPreparsedData(device, &preparsed))
        {
            HIDP_CAPS caps;
            memset(&caps, 0, sizeof(caps));
            if (HidP_GetCaps(preparsed, &caps) != HIDP_STATUS_SUCCESS)
            {
                HidD_FreePreparsedData(preparsed);
                return 0x8001002b;
            }
            const unsigned int capacity = caps.FeatureReportByteLength;
            if (capacity >= length)
            {
                const size_t allocationSize = capacity;
                unsigned char* buffer;
                if (DAT_145b67288)
                    buffer = static_cast<unsigned char*>(DAT_145b67288(allocationSize));
                else
                    buffer = static_cast<unsigned char*>(malloc(allocationSize));
                if (buffer)
                {
                    // Q14: Assign both checksum flag values before filling the report.
                    bool needsChecksum;
                    if (capacity > 0x40)
                        needsChecksum = true;
                    else
                        needsChecksum = false;
                    memset(buffer, 0, allocationSize);
                    memcpy(buffer, report, length);
                    if (needsChecksum)
                    {
                        const uint32_t checksum = getCrc32OnBtHid(0x53, buffer, length);
                        const unsigned int offset = length - 4;
                        memcpy(&buffer[offset], &checksum, sizeof(checksum));
                    }
                    const BOOLEAN sent = HidD_SetFeature(device, buffer, length);
                    result = sent ? 0 : 0x8001002b;
                    GetLastError();
                    if (DAT_145b67280)
                        DAT_145b67280(buffer);
                    else
                        free(buffer);
                }
                else
                    result = 0x80010004;
            }
            else
                result = 0x80010028;
            HidD_FreePreparsedData(preparsed);
        }
        else
            result = 0x8001002b;
    }
    return result;
}
}   // namespace f4m_141b38080

// @f4 0x141b38270
// ?_libpadSendOutputReport@@YAHHPEAEG@Z
namespace f4m_141b38280 {
extern uint8_t DAT_145b65d60[];
extern uint8_t DAT_145b66ca0[];
extern void (*DAT_145b67280)(void*);
extern void* (*DAT_145b67288)(size_t);

extern "C" unsigned char HidD_GetPreparsedData(void* apDeviceObject, void** appPreparsedData);
extern "C" int32_t HidP_GetCaps(void* apPreparsedData, void* apCapabilities);
extern "C" unsigned char HidD_FreePreparsedData(void* apPreparsedData);
extern "C" __declspec(dllimport) int WriteFile(
    void* apFile,
    const void* apBuffer,
    unsigned long aulNumberOfBytesToWrite,
    unsigned long* apNumberOfBytesWritten,
    void* apOverlapped);
extern "C" uint32_t getCrc32OnBtHid(uint8_t aucHeader, uint8_t* apBuffer, uint32_t auiSize);

static inline void* padAlloc(size_t n)
{
    if (DAT_145b67288) return DAT_145b67288(n);
    return malloc(n);
}
static inline void padFree(void* p)
{
    if (DAT_145b67280) DAT_145b67280(p);
    else free(p);
}

struct ScePadHidDevice
{
    void* pInterface;
    uint32_t uiHandle;
    void* pDeviceHandle;
    uint8_t aDeviceState[0x1D0];
};

struct SceHidCaps
{
    uint16_t usUsage;
    uint16_t usUsagePage;
    uint16_t usInputReportByteLength;
    uint16_t usOutputReportByteLength;
    uint16_t usFeatureReportByteLength;
    uint8_t aReserved[54];
};

// src: reasoned name (Sony libScePad Windows HID output report sender, 0x141b38280)
uint32_t scePadSendHidOutputReport(int32_t aiHandle, const uint8_t* apData, uint16_t ausLength)
{
    uint32_t uiStatus;
    uint16_t usResultLength;
    void* pPreparsedData;

    ScePadHidDevice* pDevice = reinterpret_cast<ScePadHidDevice*>(DAT_145b65d60);
    ScePadHidDevice* const pDevicesEnd = reinterpret_cast<ScePadHidDevice*>(DAT_145b66ca0);
    for (;;)
    {
        if (pDevice->pInterface && pDevice->uiHandle == static_cast<uint32_t>(aiHandle))
        {
            break;
        }
        ++pDevice;
        if (reinterpret_cast<intptr_t>(pDevice) >= reinterpret_cast<intptr_t>(pDevicesEnd))
        {
            uiStatus = 0x8001002Du;
            goto finish;
        }
    }

    void* pDeviceHandle = pDevice->pDeviceHandle;
    if (!pDeviceHandle)
    {
        uiStatus = 0x8001002Du;
        goto finish;
    }

    if (HidD_GetPreparsedData(pDeviceHandle, &pPreparsedData))
    {
        SceHidCaps kCaps;
        memset(&kCaps, 0, sizeof(kCaps));
        if (HidP_GetCaps(pPreparsedData, &kCaps) != 0x110000)
        {
            HidD_FreePreparsedData(pPreparsedData);
            return 0x8001002Bu;
        }

        uint32_t uiReportLength = kCaps.usOutputReportByteLength;
        usResultLength = ausLength;
        unsigned long ulBytesWritten = 0x4Eu;
        if (uiReportLength >= ausLength)
        {
            uint8_t* pBuffer = static_cast<uint8_t*>(padAlloc(uiReportLength));
            if (pBuffer)
            {
                bool bBluetooth;
                if (uiReportLength > 0x20u) { bBluetooth = true; } else { bBluetooth = false; }
                memset(pBuffer, 0, uiReportLength);
                if (bBluetooth)
                {
                    if (uiReportLength < ulBytesWritten)
                    {
                        HidD_FreePreparsedData(pPreparsedData);
                        return 0x8001002Bu;
                    }
                    pBuffer[0] = 0x11u;
                    pBuffer[1] = 0xC0u;
                    pBuffer[2] = 0x00u;
                    memcpy(pBuffer + 3, apData + 1, static_cast<int32_t>(ausLength) - 1);
                    uint32_t uiCrc = getCrc32OnBtHid(0xA2u, pBuffer, ulBytesWritten);
                    uint32_t uiCrcOffset = ulBytesWritten - 4u;
                    *reinterpret_cast<uint32_t*>(pBuffer + uiCrcOffset) = uiCrc;
                }
                else
                {
                    memcpy(pBuffer, apData, ausLength);
                    pBuffer[0] = 0x05u;
                }

                uiStatus = WriteFile(pDeviceHandle, pBuffer, uiReportLength, &ulBytesWritten, 0)
                    ? 0u
                    : 0x8001002Bu;

                padFree(pBuffer);
            }
            else
            {
                uiStatus = 0x80010004u;
            }
        }
        else
        {
            uiStatus = 0x80010028u;
        }

        HidD_FreePreparsedData(pPreparsedData);
    }
    else
    {
        uiStatus = 0x8001002Bu;
    }

finish:
    return uiStatus ? uiStatus : usResultLength;
}
}   // namespace f4m_141b38280
