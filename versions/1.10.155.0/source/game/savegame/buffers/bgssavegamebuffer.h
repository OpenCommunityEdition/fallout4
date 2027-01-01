#pragma once
#include "game/savegame/buffers/bgssaveloadbuffer.h"

class Actor;
class BGSSaveLoadFile;
class NiColorA;
class NiMatrix3;
class NiPoint2;
class NiPoint3;
class NiPoint3A;
class NiQuaternion;
class TESForm;
class TESObjectREFR;
class hkQuaternionf;
class hkVector4f;

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm * GetForm();
    virtual TESObjectREFR * GetReference();
    virtual Actor * GetActor();
    BGSSaveGameBuffer();
    unsigned char GetVersion() const;
    void Save(BGSSaveLoadFile * apFile, unsigned int aiSize);
    void Save(BGSSaveLoadFile * apFile);
    unsigned int GetBufferPosition() const;
    const BGSSaveLoadBuffer & GetBuffer() const;
    void ClearPosition();
    unsigned int GetDataSize();
    unsigned int GetDebugOverhead();
    void SaveFormID(const TESForm * aiFormID, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);
    void SaveString(const char * apString, unsigned int aiUnusuedMetaDataArg);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);
    void SaveVariableSizedValue(unsigned int aiVariableValue);
    void SaveDataEndian(const void * apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const NiPoint3A * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const NiMatrix3 * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const NiColorA * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const hkQuaternionf * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const NiQuaternion * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const hkVector4f * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const NiPoint3 * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const NiPoint2 * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const double * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const float * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const unsigned __int64 * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const __int64 * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const unsigned int * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const int * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const unsigned short * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const short * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const unsigned char * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const char * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const bool * apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
protected:
    void SaveDataToBuffer(const void * apData, unsigned int aiSize, bool abDirectSave);
    void SaveDataToBuffer(const void * apData, unsigned int aiSize, unsigned int aiPosition, bool abDirectSave);
    void ExpandBuffer(unsigned int auiMinSize);
    void ShiftBuffer(unsigned int aiPosition, int aiAmount);
    BGSSaveLoadBuffer Buffer;  // 0x8
    unsigned int iBufferSize;  // 0x10
    unsigned int iBufferPosition;  // 0x14
};
