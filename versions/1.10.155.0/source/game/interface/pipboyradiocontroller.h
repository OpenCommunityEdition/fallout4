#pragma once

class PipboyRadioController {
public:
    PipboyRadioController();
    void SetRadioStation(float afStation, bool abTemporary);
    void SetChaseStation(float afNewStation) { fChaseStation = afNewStation; }
    void UpdateStationChase();
    float QRadioTargetFreq() { return fChaseStation; }
private:
    float fChaseStation;
};
