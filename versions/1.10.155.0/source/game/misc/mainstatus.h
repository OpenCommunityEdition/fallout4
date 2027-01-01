#pragma once

namespace MainStatus { struct StageEvent; }

namespace MainStatus {

struct StageEvent {
    enum AppStage {
        Created,
        InitialLoadPreFormInit,
        InitialLoad,
        ShuttingDown,
    };
private:
    StageEvent(const MainStatus::StageEvent & aeStage);
public:
    StageEvent(MainStatus::StageEvent::AppStage aeStage);
    MainStatus::StageEvent::AppStage QStage() const;
private:
    MainStatus::StageEvent & operator=(const MainStatus::StageEvent &);
    MainStatus::StageEvent::AppStage eStage;  // 0x0
};

}  // namespace MainStatus
