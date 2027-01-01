#pragma once

class BGSEquipIndex;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class BGSEquipIndex {
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}
    unsigned int QIndex() const { return uiIndex; }
    bool QValid() const { return uiIndex != 0xFFFFFFFF; }
    bool operator==(BGSEquipIndex aEquipIndex) const { return uiIndex == aEquipIndex.uiIndex; }
    bool operator!=(BGSEquipIndex aEquipIndex) const { return uiIndex != aEquipIndex.uiIndex; }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    static const BGSEquipIndex DEFAULT;
    static const BGSEquipIndex INVALID;
protected:
    unsigned int uiIndex;
};
