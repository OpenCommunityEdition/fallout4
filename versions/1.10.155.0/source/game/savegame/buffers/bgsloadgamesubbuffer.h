#pragma once
#include "bscore/bsthashmap.h"
#include "game/savegame/bgssaveloaddefines.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"

class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSLoadGameSubBuffer;
class BGSSaveFormBuffer;
class BGSSaveGameBuffer;
class TESForm;
template <class T, class U> struct BSTDefaultScatterTable;

struct BGSSubBufferHeader {
    unsigned char cVersion;  // 0x0
};

class BGSLoadGameSubBuffer {
public:
    BGSLoadGameSubBuffer(BGSSaveFormBuffer & arBuffer);
    BGSLoadGameSubBuffer();
    void DeleteBuffer();
    void LoadAnimation(TESForm * apForm);
    void LoadCharController(TESForm * apForm);
    void LoadHavokData(TESForm * apForm);
    void SaveAnimation(TESForm * apForm);
    void SaveHavokData(TESForm * apForm);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void CreateLoadFormData(BGSLoadFormBuffer & arBuffer, TESForm * apForm);
    operator bool() const;
protected:
    void CopyBuffer(BGSSaveFormBuffer * apSaveGameBuffer);
    BGSSaveLoadBuffer Buffer;  // 0x0
};

class BGSSaveLoadQueuedSubBufferMap {
public:
    typedef BSTHashMap<TESForm *, BGSLoadGameSubBuffer, BSTDefaultScatterTable> MapType;
    BGSSaveLoadQueuedSubBufferMap();
    ~BGSSaveLoadQueuedSubBufferMap();
    void QueueSubBuffer(QUEUED_SUB_BUFFER_TYPE aeType, BGSLoadFormBuffer * apLoadFormBuffer, TESForm * apParentForm);
    void LoadAllQueuedSubBuffers();
    void ClearQueuedSubBuffer(TESForm * apForm);
protected:
    void LoadQueuedSubBuffers(QUEUED_SUB_BUFFER_TYPE aeType);
    BSTHashMap<TESForm *, BGSLoadGameSubBuffer, BSTDefaultScatterTable> QueuedSubBuffers[3];  // 0x0
};
