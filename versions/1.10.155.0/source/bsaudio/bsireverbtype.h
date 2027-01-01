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
    int GetRoomLevel() const;
    int GetRoomHFLevel() const;
    float GetDecayTime() const;
    float GetDecayHFRatio() const;
    int GetReflectionLevel() const;
    float GetReflectionDelay() const;
    int GetReverbLevel() const;
    float GetReverbDelay() const;
    float GetDiffusion() const;
    float GetDensity() const;
    float GetHFReference() const;
};
