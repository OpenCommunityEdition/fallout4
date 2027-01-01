#pragma once

class BGSTerrainNode;
class BGSTerrainVisibilityData;
class BSBitFieldHeapAllocator;
class TESFile;
template <class T> class BSBitField;

class BGSTerrainVisibilityData {
public:
    BGSTerrainVisibilityData(BGSTerrainVisibilityData * pVisibilityBits);
    BGSTerrainVisibilityData(BSBitField<BSBitFieldHeapAllocator> * pVisibilityBits);
    ~BGSTerrainVisibilityData();
    bool QVisible(BGSTerrainNode * apNode) const;
    void SetVisible(BGSTerrainNode * apNode, const bool abVisible);
    void Load(TESFile * apFile);
private:
    BSBitField<BSBitFieldHeapAllocator> * pVisData;  // 0x0
};
