#pragma once

class BGSEquipIndex;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class BGSEquipIndex {
public:
    BGSEquipIndex(unsigned int auiIndex);
    unsigned int QIndex() const;
    bool QValid() const;
    bool operator==(BGSEquipIndex aEquipIndex) const;
    bool operator!=(BGSEquipIndex aEquipIndex) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    static const BGSEquipIndex DEFAULT;
    static const BGSEquipIndex INVALID;
protected:
    unsigned int uiIndex;  // 0x0
};
