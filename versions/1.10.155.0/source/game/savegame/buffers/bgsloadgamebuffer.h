#pragma once
#include "game/savegame/buffers/bgssaveloadbuffer.h"

class BGSSaveLoadFile;
class BSFixedString;
class BSFixedStringCS;
class NiColorA;
class NiMatrix3;
class NiPoint2;
class NiPoint3;
class NiPoint3A;
class NiQuaternion;
class hkQuaternionf;
class hkVector4f;

class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();
    BGSLoadGameBuffer();
    void Load(BGSSaveLoadFile * apFile, unsigned int aiSize);
    void Load(BGSSaveLoadFile * apFile);
    void DeleteBuffer();
    const BGSSaveLoadScrapBuffer & GetBuffer() const;
    void SetBuffer(const BGSSaveLoadScrapBuffer & arBuffer, unsigned int aiSize, unsigned int aiPosition);
    void SetBufferSize(unsigned int auiSize);
    void CopyBuffer(const char * apBuffer, unsigned int auiSize);
    bool LoadFormID(unsigned int & aiFormID);
    void LoadStringA(BSFixedStringCS & arFixedString);
    void LoadStringA(BSFixedString & arFixedString);
    char * LoadStringA(char * arFixedString);
    unsigned int LoadVariableSizedValue();
    char * QBufferPtr();
    void AdvanceBuffer(unsigned int auiPosition, unsigned int auiNumBytes);
    void AdvanceBuffer(unsigned int aiNumBytes);
    unsigned int QBufferPosition() const;
    void Reset();
    void LoadDataEndian(void * apData, unsigned int auiSize, unsigned int auiElementSize);
    void LoadData(NiPoint3A * apData, unsigned int auiSize);
    void LoadData(NiMatrix3 * apData, unsigned int auiSize);
    void LoadData(NiColorA * apData, unsigned int auiSize);
    void LoadData(hkQuaternionf * apData, unsigned int auiSize);
    void LoadData(NiQuaternion * apData, unsigned int auiSize);
    void LoadData(hkVector4f * apData, unsigned int auiSize);
    void LoadData(NiPoint3 * apData, unsigned int auiSize);
    void LoadData(NiPoint2 * apData, unsigned int auiSize);
    void LoadData(double * apData, unsigned int auiSize);
    void LoadData(float * apData, unsigned int auiSize);
    void LoadData(unsigned __int64 * apData, unsigned int auiSize);
    void LoadData(__int64 * apData, unsigned int auiSize);
    void LoadData(unsigned int * apData, unsigned int auiSize);
    void LoadData(int * apData, unsigned int auiSize);
    void LoadData(unsigned short * apData, unsigned int auiSize);
    void LoadData(short * apData, unsigned int auiSize);
    void LoadData(unsigned char * apData, unsigned int auiSize);
    void LoadData(char * apData, unsigned int auiSize);
    void LoadData(bool * apData, unsigned int auiSize);
    void LoadDataHalf(NiMatrix3 * apData, unsigned int auiSize);
    void LoadDataHalf(NiColorA * apData, unsigned int auiSize);
    void LoadDataHalf(hkQuaternionf * apData, unsigned int auiSize);
    void LoadDataHalf(NiQuaternion * apData, unsigned int auiSize);
    void LoadDataHalf(hkVector4f * apData, unsigned int auiSize);
    void LoadDataHalf(NiPoint3 * apData, unsigned int auiSize);
    void LoadDataHalf(NiPoint2 * apData, unsigned int auiSize);
    void LoadDataHalf(float * apData, unsigned int auiSize);
protected:
    void LoadDataFromBuffer(void * apData, unsigned int aiSize);
    BGSSaveLoadScrapBuffer Buffer;  // 0x8
    unsigned int iBufferSize;  // 0x20
    unsigned int iBufferPosition;  // 0x24
};
