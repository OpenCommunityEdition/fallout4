#pragma once
#include "bscore/bstpoint2.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/misc/handlemanager.h"

class BGSSaveLoadFile;
class BSFixedString;
class BSFixedStringCS;
class NiColorA;
class NiMatrix3;
class NiPoint2;
class NiPoint3;
class NiPoint3A;
class NiQuaternion;
class TESForm;
class hkQuaternionf;
class hkVector4f;

class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion();
    BGSLoadGameBuffer();
    void Load(BGSSaveLoadFile *apFile, unsigned int aiSize);
    void Load(BGSSaveLoadFile *apFile);

    void DeleteBuffer() {
        Buffer.DeleteBuffer();
        iBufferSize = 0;
        iBufferPosition = 0;
    }

    const BGSSaveLoadScrapBuffer &GetBuffer() const { return Buffer; }
    void SetBuffer(const BGSSaveLoadScrapBuffer &arBuffer, unsigned int aiSize, unsigned int aiPosition);
    void SetBufferSize(unsigned int auiSize);

    void CopyBuffer(const char *apBuffer, unsigned int auiSize) {
        Buffer.CopyBuffer(apBuffer, auiSize);
        iBufferSize = auiSize;
        iBufferPosition = 0;
    }

    bool LoadFormID(unsigned int &aiFormID);
    void LoadStringA(BSFixedStringCS &arFixedString);
    void LoadStringA(BSFixedString &arFixedString);
    char *LoadStringA(char *arFixedString);
    unsigned int LoadVariableSizedValue();

    char *QBufferPtr() { return Buffer.QBufferPtr(); }
    void AdvanceBuffer(unsigned int auiPosition, unsigned int auiNumBytes) { iBufferPosition = auiPosition + auiNumBytes; }
    void AdvanceBuffer(unsigned int aiNumBytes) { iBufferPosition += aiNumBytes; }
    unsigned int QBufferPosition() const { return iBufferPosition; }

    void Reset() {
        iBufferSize = Buffer.QSize();
        iBufferPosition = 0;
    }

    void LoadDataEndian(void *apData, unsigned int auiSize, unsigned int auiElementSize);

    void LoadData(bool *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 1); }
    void LoadData(char *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 1); }
    void LoadData(unsigned char *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 1); }
    void LoadData(short *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 2); }
    void LoadData(unsigned short *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 2); }
    void LoadData(int *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 4); }
    void LoadData(unsigned int *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 4); }
    void LoadData(__int64 *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 8); }
    void LoadData(unsigned __int64 *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 8); }
    void LoadData(float *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 4); }
    void LoadData(double *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 8); }
    void LoadData(NiPoint2 *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 4); }
    void LoadData(NiPoint3 *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 4); }
    void LoadData(hkVector4f *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 4); }
    void LoadData(NiQuaternion *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 4); }
    void LoadData(hkQuaternionf *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 4); }
    void LoadData(NiColorA *apData, unsigned int auiSize) { LoadDataEndian(apData, auiSize, 4); }
    void LoadData(NiMatrix3 *apData, unsigned int auiSize);
    void LoadData(NiPoint3A *apData, unsigned int auiSize);

    template <class T>
    void LoadData(BSTPoint2<T, BSTPointDefaultOps<T> > *apData, unsigned int auiSize) {
        LoadDataEndian(apData, auiSize, sizeof(T));
    }

    void LoadDataHalf(float *apData, unsigned int auiSize);
    void LoadDataHalf(NiPoint2 *apData, unsigned int auiSize) { LoadDataHalf(reinterpret_cast<float *>(apData), auiSize); }
    void LoadDataHalf(NiPoint3 *apData, unsigned int auiSize) { LoadDataHalf(reinterpret_cast<float *>(apData), auiSize); }
    void LoadDataHalf(hkVector4f *apData, unsigned int auiSize) { LoadDataHalf(reinterpret_cast<float *>(apData), auiSize); }
    void LoadDataHalf(NiQuaternion *apData, unsigned int auiSize) { LoadDataHalf(reinterpret_cast<float *>(apData), auiSize); }
    void LoadDataHalf(hkQuaternionf *apData, unsigned int auiSize) { LoadDataHalf(reinterpret_cast<float *>(apData), auiSize); }
    void LoadDataHalf(NiColorA *apData, unsigned int auiSize) { LoadDataHalf(reinterpret_cast<float *>(apData), auiSize); }
    void LoadDataHalf(NiMatrix3 *apData, unsigned int auiSize);

    template <class T>
    bool LoadFormID(T *&apForm) {
        unsigned int iFormID = 0;
        bool bResult = LoadFormID(iFormID);
        apForm = dynamic_cast<T *>(TESForm::GetFormByNumericID(iFormID));
        return bResult;
    }

    template <class T, class U>
    bool LoadFormID(BSPointerHandle<T, U> &arHandle) {
        T *pObject = nullptr;
        bool bResult = LoadFormID(pObject);
        arHandle = BSPointerHandleManagerInterface<T, HandleManager>::GetHandle(pObject);
        return bResult;
    }

protected:
    void LoadDataFromBuffer(void *apData, unsigned int aiSize);
    BGSSaveLoadScrapBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};
