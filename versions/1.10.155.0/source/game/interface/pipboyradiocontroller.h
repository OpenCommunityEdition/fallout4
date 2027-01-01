#pragma once

class PipboyRadioController {
public:
    PipboyRadioController();
    void SetRadioStation(float afStation, bool abTemporary);
    void SetChaseStation(float afNewStation);
    void UpdateStationChase();
    float QRadioTargetFreq();
private:
    float fChaseStation;  // 0x0
};
