#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <new>

// @f4 0x141c66580
// NiMeshPSysData::SaveBinary   nimeshpsysdata.cpp:278
namespace f4m_141c66590 {
struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t Write(const void* buffer, size_t byteCount);

    size_t bytesWritten;
};

struct NiObject;

struct NiStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SaveLinkID(NiObject* object);

    uint8_t padding_8[0x398];
    NiBinaryStream* binaryStream;

    template <class T> void WriteValue(T value) {
        NiBinaryStream* sink = binaryStream;
        sink->bytesWritten += sink->Write(&value, sizeof(T));
    }

    void WriteBytes(const void* buffer, size_t byteCount) {
        NiBinaryStream* sink = binaryStream;
        sink->bytesWritten += sink->Write(buffer, byteCount);
    }
};

struct NiMeshPSysData;

void NiPSysData_SaveBinary(NiMeshPSysData* data, NiStream* stream);

struct PoolEntry {
    uint8_t padding_0[0x10];
    uint16_t maxSize;
};

struct NiMeshPSysData {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void SaveBinary(NiStream* stream);

    uint8_t base_8[0xa8];
    NiObject* particleMeshes;
    bool fillPoolsOnLoad;
    uint8_t padding_b9[3];
    uint32_t defaultPoolSize;
    uint8_t padding_c0[8];
    PoolEntry** pools;
    uint8_t padding_d0[2];
    uint16_t poolCount;
};

// src: RTTI (NiMeshPSysData, virtual function slot 30); the method name and field names come from the New Vegas twin
void NiMeshPSysData::SaveBinary(NiStream* stream)
{
    NiPSysData_SaveBinary(this, stream);
    stream->WriteBytes(&defaultPoolSize, 4);
    stream->WriteValue(fillPoolsOnLoad);
    stream->WriteValue<uint32_t>(poolCount);
    for (uint32_t i = 0; i < poolCount; ++i) {
        if (pools[i]) {
            stream->WriteValue<uint32_t>(pools[i]->maxSize);
        } else {
            stream->WriteValue<uint32_t>(0);
        }
    }
    stream->SaveLinkID(particleMeshes);
}
}   // namespace f4m_141c66590

// @f4 0x142af2c60
// `dynamic initializer for 'NiMeshPSysData::ms_RTTI''   nimeshpsysdata.cpp:20
namespace f4m_142af2c70 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t NiMeshPSysData_ms_RTTI;
extern uint8_t NiPSysData_ms_RTTI;
}

// init_ms_RTTI: register the NiMeshPSysData type.
void init_ms_RTTI()
{
    NiRTTI_ctor(&NiMeshPSysData_ms_RTTI, "NiMeshPSysData", &NiPSysData_ms_RTTI);
}
}   // namespace f4m_142af2c70
