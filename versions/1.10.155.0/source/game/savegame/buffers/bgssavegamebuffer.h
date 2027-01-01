#pragma once
#include "bscore/bstpoint2.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "shared/misc/handlemanager.h"

class Actor;
class BGSSaveLoadFile;
class NiMatrix3;
class NiPoint3A;
class TESForm;
class TESObjectREFR;
class hkQuaternionf;
class hkVector4f;

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm *GetForm() { return nullptr; }
    virtual TESObjectREFR *GetReference() { return nullptr; }
    virtual Actor *GetActor() { return nullptr; }
    BGSSaveGameBuffer();
    unsigned char GetVersion() const;
    void Save(BGSSaveLoadFile *apFile, unsigned int aiSize);
    void Save(BGSSaveLoadFile *apFile);
    unsigned int GetBufferPosition() const { return iBufferPosition; }
    const BGSSaveLoadBuffer &GetBuffer() const { return Buffer; }
    void ClearPosition() { iBufferPosition = 0; }
    unsigned int GetDataSize() { return iBufferPosition; }
    unsigned int GetDebugOverhead() { return 0; }
    void SaveFormID(const TESForm *aiFormID, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);
    void SaveString(const char *apString, unsigned int aiUnusuedMetaDataArg);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition);
    void SaveVariableSizedValue(unsigned int aiVariableValue);
    void SaveDataEndian(const void *apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 1, aiUnusuedMetaDataArg);
    }

    void SaveData(const char *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 1, aiUnusuedMetaDataArg);
    }

    void SaveData(const unsigned char *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 1, aiUnusuedMetaDataArg);
    }

    void SaveData(const short *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 2, aiUnusuedMetaDataArg);
    }

    void SaveData(const unsigned short *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(unsigned short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 2, aiUnusuedMetaDataArg);
    }

    void SaveData(const int *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 4, aiUnusuedMetaDataArg);
    }

    void SaveData(const unsigned int *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 4, aiUnusuedMetaDataArg);
    }

    void SaveData(const __int64 *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(__int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 8, aiUnusuedMetaDataArg);
    }

    void SaveData(const unsigned __int64 *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(unsigned __int64))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 8, aiUnusuedMetaDataArg);
    }

    void SaveData(const float *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 4, aiUnusuedMetaDataArg);
    }

    void SaveData(const double *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(double))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 8, aiUnusuedMetaDataArg);
    }

    void SaveData(const NiPoint2 *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(NiPoint2))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 4, aiUnusuedMetaDataArg);
    }

    void SaveData(const NiPoint3 *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(NiPoint3))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 4, aiUnusuedMetaDataArg);
    }

    void SaveData(const hkVector4f *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        SaveDataEndian(apData, auiSize, 4, aiUnusuedMetaDataArg);
    }

    void SaveData(const NiQuaternion *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(NiQuaternion))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 4, aiUnusuedMetaDataArg);
    }

    void SaveData(const hkQuaternionf *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        SaveDataEndian(apData, auiSize, 4, aiUnusuedMetaDataArg);
    }

    void SaveData(const NiColorA *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        if (auiSize == sizeof(NiColorA))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, 4, aiUnusuedMetaDataArg);
    }

    void SaveData(const NiMatrix3 *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveData(const NiPoint3A *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveData(const BSTPoint2<T, BSTPointDefaultOps<T> > *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg) {
        SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }

    template <class T, class U>
    void SaveFormID(BSPointerHandle<T, U> ahHandle, unsigned int aiUnusuedMetaDataArg) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spObject(ahHandle);
        SaveFormID(spObject, aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData) {
        unsigned int iNewPosition = iBufferPosition + sizeof(T);
        if (iNewPosition > iBufferSize)
            ExpandBuffer(iNewPosition);
        T *pBuffer = reinterpret_cast<T *>(BGSSaveLoadBufferPointer(Buffer) + iBufferPosition);
        *pBuffer = aData;
        iBufferPosition = iNewPosition;
    }

protected:
    void SaveDataToBuffer(const void *apData, unsigned int aiSize, bool abDirectSave) {
        SaveDataToBuffer(apData, aiSize, iBufferPosition, abDirectSave);
    }

    void SaveDataToBuffer(const void *apData, unsigned int aiSize, unsigned int aiPosition, bool abDirectSave);

    void ExpandBuffer(unsigned int auiMinSize);
    void ShiftBuffer(unsigned int aiPosition, int aiAmount);
    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};
