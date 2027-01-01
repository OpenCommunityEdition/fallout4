#pragma once

struct BGSAppPausedEvent;

struct BGSAppPausedEvent {
private:
    BGSAppPausedEvent(const BGSAppPausedEvent & aPaused);
public:
    BGSAppPausedEvent(bool aPaused);
    bool QAppPaused() const;
private:
    BGSAppPausedEvent & operator=(const BGSAppPausedEvent &);
    bool Paused;  // 0x0
};
