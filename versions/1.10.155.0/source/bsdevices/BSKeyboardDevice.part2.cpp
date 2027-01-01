#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

// @f4 0x141b315f0
// BSKeyboardDevice::BSKeyboardDevice   bskeyboarddevice.cpp:23
namespace f4m_141b31600 {
extern "C" __declspec(dllimport) long strtol(const char* str, char** endptr, int base);

extern "C" uint32_t DAT_143846610;
extern "C" uint32_t DAT_143846614;
extern "C" const char KeyboardMapString[];
extern "C" const char KeyboardMapLocaleDiffs_DE[];
extern "C" const char KeyboardMapLocaleDiffs_FR[];
extern "C" const char KeyboardMapLocaleDiffs_IT[];
extern "C" const char KeyboardMapLocaleDiffs_ES[];
extern "C" void* DAT_142e0e448;

struct Device_141b31600 {
    void* vtbl;                  
    uint32_t unk08;              
    uint32_t unk0c;              
    uint64_t unk10;              
    uint32_t unk18;              
    uint32_t unk1c;              
    uint32_t unk20;              
    uint32_t unk24;              
    void* unk28;                 
    uint64_t unk30;              
    uint32_t unk38;              
    uint32_t unk3c;              
    uint64_t unk40;              
    uint32_t unk48;              
    uint32_t unk4c;              
    uint32_t unk50;              
    uint32_t unk54;              
    void* unk58;                 
    uint64_t unk60;              
    uint32_t unk68;              
    uint32_t unk6c;              
};

struct LayoutData_141b31600 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
};

void NiMemStream_ctor(LayoutData_141b31600* dest, const char* source, size_t length);
void BSInputDevice_LoadButtonInfoFromStream(Device_141b31600* device, LayoutData_141b31600* data);
void BSKeyboardDevice_LoadLocaleDiffsFromStream(Device_141b31600* device, LayoutData_141b31600* data);
void NiMemStream_dtor(LayoutData_141b31600* data);

Device_141b31600* BSKeyboardDevice_ctor(Device_141b31600* device)
{
    device->unk08 = 0;
    device->unk0c = 0;
    (&device->unk28)[0] = &DAT_143846610;
    device->unk1c = 0;
    device->unk20 = 0;
    device->unk24 = 0;
    device->unk38 = 0;
    device->unk3c = 0;
    (&device->unk4c)[0] = 0;
    device->unk50 = 0;
    device->unk54 = 0;
    (&device->unk68)[0] = 0;
    device->unk6c = 0;
    device->unk58 = &DAT_143846614;
    device->vtbl = &DAT_142e0e448;

    char buffer[16];
    LayoutData_141b31600 local30;
    LayoutData_141b31600 local68;

    NiMemStream_ctor(&local68, KeyboardMapString, 0x56c);
    BSInputDevice_LoadButtonInfoFromStream(device, &local68);

    char* end = buffer + 8;
    if (GetKeyboardLayoutNameA(buffer)) {
        uint16_t layout = (uint16_t)strtol(buffer, &end, 16);
        const char* name;
        switch (layout) {
        case 0x407: name = KeyboardMapLocaleDiffs_DE; break;
        case 0x40c: name = KeyboardMapLocaleDiffs_FR; break;
        case 0x410: name = KeyboardMapLocaleDiffs_IT; break;
        case 0x80a: name = KeyboardMapLocaleDiffs_ES; break;
        default: goto cleanup;
        }
        NiMemStream_ctor(&local30, name, strlen(name));
        BSKeyboardDevice_LoadLocaleDiffsFromStream(device, &local30);
        NiMemStream_dtor(&local30);
    }
cleanup:
    NiMemStream_dtor(&local68);
    return device;
}
}   // namespace f4m_141b31600

// @f4 0x141b31730
// BSKeyboardDevice::LoadLocaleDiffsFromStream   bskeyboarddevice.cpp:57
namespace f4m_141b31740 {
class BSFixedStringCS {
public:
  BSFixedStringCS() throw();
  BSFixedStringCS(const char *) throw();
  ~BSFixedStringCS() throw();
  BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
  BSFixedStringCS &operator=(BSFixedStringCS &&) throw();
  const char *data;
};

class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual bool IsGood() const;
  unsigned __int64 GetLine(char *pBuffer, unsigned __int64 uiMaxBytes) throw();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue) throw();
}

template <class K, class V> class BSTHashMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  void *hashPolicy;
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *find(const K &key) const throw() {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *result = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            result = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return result;
  }
  bool GetAt(const K &key, V &value) const throw() {
    Entry *entry = find(key);
    bool found = entry != 0;
    if (found)
      value = entry->value;
    return found;
  }
};

class BSInputDevice {
public:
  struct InputButton {
    BSFixedStringCS strName;
    float fHeldDownSecs;
    unsigned uiKeycode;
  };
  virtual void Initialize() = 0;
  int eDeviceType;
  int iDeviceID;
  BSTHashMap<unsigned, InputButton *> deviceButtons;
  BSTHashMap<BSFixedStringCS, unsigned> buttonNameIDMap;
};

class BSKeyboardDevice : public BSInputDevice {
protected:
  void LoadLocaleDiffsFromStream(NiBinaryStream &arStream);
};

// src: PC_PDB_2019 0x141b31740
void BSKeyboardDevice::LoadLocaleDiffsFromStream(NiBinaryStream &arStream) {
  if (!arStream.IsGood())
    return;
  char pbufferA[1024] = {0};
  char tempString[1024];
  while (arStream.GetLine(pbufferA, sizeof(pbufferA))) {
    char *pcontext = 0;
    BSFixedStringCS localeButtonName;
    unsigned uihardwareVal = 0;
    strncpy_s(tempString, sizeof(tempString), pbufferA, sizeof(tempString) - 1);
    tempString[1023] = 0;
    localeButtonName = BSFixedStringCS(strtok_s(tempString, "\t\r", &pcontext));
    sscanf_s(strtok_s(0, "\t\r", &pcontext), "%x", &uihardwareVal);
    InputButton *pbutton;
    if (deviceButtons.GetAt(uihardwareVal, pbutton))
      pbutton->strName = localeButtonName;
  }
}
}   // namespace f4m_141b31740

// @f4 0x141b31900
// BSKeyboardDevice::`scalar deleting destructor'
namespace f4m_141b31910 {
extern "C" {
    extern const void* DAT_142e0db18[];
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor(void* p);
    void BSTScatterTableBase_dtor_2(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* BSKeyboardDevice_scalar_deleting_destructor(Obj* self, uint32_t flags) {
    self->vptr = DAT_142e0db18;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor(&self->m48);
    BSTScatterTableBase_dtor_2(&self->m18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141b31910
