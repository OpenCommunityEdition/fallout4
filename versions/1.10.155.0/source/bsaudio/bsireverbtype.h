#pragma once

class BSIReverbType {
protected:
    virtual int DoGetRoomLevel() const = 0;
    virtual int DoGetRoomHFLevel() const = 0;
    virtual float DoGetDecayTime() const = 0;
    virtual float DoGetDecayHFRatio() const = 0;
    virtual int DoGetReflectionLevel() const = 0;
    virtual float DoGetReflectionDelay() const = 0;
    virtual int DoGetReverbLevel() const = 0;
    virtual float DoGetReverbDelay() const = 0;
    virtual float DoGetDiffusion() const = 0;
    virtual float DoGetDensity() const = 0;
    virtual float DoGetHFReference() const = 0;
public:
    int GetRoomLevel() const { return DoGetRoomLevel(); }
    int GetRoomHFLevel() const { return DoGetRoomHFLevel(); }
    float GetDecayTime() const { return DoGetDecayTime(); }
    float GetDecayHFRatio() const { return DoGetDecayHFRatio(); }
    int GetReflectionLevel() const { return DoGetReflectionLevel(); }
    float GetReflectionDelay() const { return DoGetReflectionDelay(); }
    int GetReverbLevel() const { return DoGetReverbLevel(); }
    float GetReverbDelay() const { return DoGetReverbDelay(); }
    float GetDiffusion() const { return DoGetDiffusion(); }
    float GetDensity() const { return DoGetDensity(); }
    float GetHFReference() const { return DoGetHFReference(); }
};
