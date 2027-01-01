#pragma once

class bhkEntityListener {
public:
    virtual ~bhkEntityListener();
    virtual void Update(float) = 0;
};
