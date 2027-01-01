#include "f4_common.h"


// @f4 0x140a373b0
// HUDFloatingQuestMarkers::QuestMarker::SetCompassMarkerData   hudfloatingquestmarkers.cpp:43
namespace f4m_140a373c0 {
class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    const char* QString() const;
    bool operator!=(const BSFixedStringCS& other) const { return entry != other.entry; }

private:
    const void* entry;
};

struct MarkerWorldPoint {
    float x, y, z;

    MarkerWorldPoint& operator=(const MarkerWorldPoint& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct MarkerScreenPoint {
    float x, y;
};

class HUDMarkerData {
public:
    const BSFixedStringCS& GetMajorFrame() const;
    float CalculateFloatingQuestMarkerAlpha() const;

    uint32_t referenceHandle;
    MarkerWorldPoint worldPosition;
    MarkerScreenPoint screenPosition;
    float bearing;
    float distanceSquared;
    float distance;
    uint32_t iconType;
    uint32_t relativeHeight;
    uint32_t discoveryState;
    uint32_t mapMarkerType;
    bool isActive;
    bool useAlternateColor;
};

class BSGFxDisplayObject {
public:
    bool BSGFxDisplayObject_GotoAndStop(const char* frame);  // GotoAndPlay

private:
    void* displayStorage[6];
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
    void SetToHUDColor(bool alternateColor);

private:
    unsigned char shaderStorage[0xb0 - sizeof(BSGFxDisplayObject)];
};

class BSGFxDisplayObjectScopedUpdate {
public:
    explicit BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject&);
    ~BSGFxDisplayObjectScopedUpdate();
    void BSGFxDisplayObjectScopedUpdate_SetX(float x);  // SetX
    void BSGFxDisplayObjectScopedUpdate_SetY(float y);  // SetY
    void SetAlpha(float alpha);

private:
    BSGFxDisplayObject* displayObject;
    unsigned char displayInfoStorage[0x1d0 - sizeof(BSGFxDisplayObject*)];
};

class HUDFloatingQuestMarkers {
public:
    class QuestMarker : public BSGFxShaderFXTarget {
    public:
        void SetCompassMarkerData(const HUDMarkerData&);

    private:
        HUDMarkerData markerData;
        BSFixedStringCS majorFrame;
        bool useAlternateColor;
    };
};

template <class T>
bool AssignIfChanged(T& current, const T& value)
{
    if (current != value) {
        current = value;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x140a373c0
void HUDFloatingQuestMarkers::QuestMarker::SetCompassMarkerData(const HUDMarkerData& data)
{
    const BSFixedStringCS& frame = (markerData = data).GetMajorFrame();
    const bool changedFrame = AssignIfChanged(majorFrame, frame);
    if (AssignIfChanged(useAlternateColor, markerData.useAlternateColor) || changedFrame) {
        if (changedFrame) {
            BSGFxDisplayObject_GotoAndStop(majorFrame.QString());
        }
        SetToHUDColor(useAlternateColor);
    }
    const float alpha = markerData.CalculateFloatingQuestMarkerAlpha();
    BSGFxDisplayObjectScopedUpdate update(*this);
    update.BSGFxDisplayObjectScopedUpdate_SetX(markerData.screenPosition.x);
    update.BSGFxDisplayObjectScopedUpdate_SetY(markerData.screenPosition.y);
    update.SetAlpha(alpha);
}
}   // namespace f4m_140a373c0
