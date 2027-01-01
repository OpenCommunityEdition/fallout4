#pragma once

struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;

struct MovementPlannerUpdateDataSmallDelta {
private:
    MovementPlannerUpdateDataSmallDelta(const MovementPlannerUpdateDataSmallDelta & afTimeDelta);
public:
    MovementPlannerUpdateDataSmallDelta(float afTimeDelta) : fTimeDelta(afTimeDelta) {}
    MovementPlannerUpdateDataSmallDelta();
private:
    const MovementPlannerUpdateDataSmallDelta & operator=(const MovementPlannerUpdateDataSmallDelta &);
public:
    float fTimeDelta;  // 0x0
};

struct MovementPlannerUpdateDataLargeDelta {
private:
    MovementPlannerUpdateDataLargeDelta(const MovementPlannerUpdateDataLargeDelta & afTimeDelta);
public:
    MovementPlannerUpdateDataLargeDelta(float afTimeDelta) : fTimeDelta(afTimeDelta) {}
    MovementPlannerUpdateDataLargeDelta();
private:
    const MovementPlannerUpdateDataLargeDelta & operator=(const MovementPlannerUpdateDataLargeDelta &);
public:
    float fTimeDelta;  // 0x0
};
