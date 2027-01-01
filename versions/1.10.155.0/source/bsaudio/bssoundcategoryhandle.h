#pragma once

class BSISoundCategory;

class BSSoundCategoryHandle {
protected:
    BSSoundCategoryHandle();
public:
    BSSoundCategoryHandle(BSISoundCategory * apCategory);
    void Pause(bool abExclusive, unsigned short ausFadeOverMS);
    void Unpause(bool abExclusive, unsigned short ausFadeOverMS);
    void Mute(bool abExclusive, unsigned short ausFadeOverMS);
    void Unmute(bool abExclusive, unsigned short ausFadeOverMS);
    void FadeTo(bool abExclusive, unsigned short ausAttenuationLevel, unsigned short ausFadeOverMS);
    void SetVolume(float afVolume);
    void SetFrequency(float afFrequencyCoeffecient);
protected:
    BSISoundCategory * pCategory;  // 0x0
};
