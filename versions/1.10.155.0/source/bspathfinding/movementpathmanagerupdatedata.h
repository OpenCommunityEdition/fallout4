#pragma once

struct MovementPathManagerUpdateData;

struct MovementPathManagerUpdateData {
    enum UPDATE_TYPE {
        SMALL_DELTA_UPDATE,
        LARGE_DELTA_UPDATE,
    };
private:
    MovementPathManagerUpdateData(const MovementPathManagerUpdateData &);
public:
    MovementPathManagerUpdateData(float afTimeDelta, MovementPathManagerUpdateData::UPDATE_TYPE aeUpdateType) :
        fTimeDelta(afTimeDelta),
        eUpdateType(aeUpdateType) {
    }
    MovementPathManagerUpdateData();
private:
    const MovementPathManagerUpdateData & operator=(const MovementPathManagerUpdateData &);
public:
    float fTimeDelta;  // 0x0
    MovementPathManagerUpdateData::UPDATE_TYPE eUpdateType;  // 0x4
};
