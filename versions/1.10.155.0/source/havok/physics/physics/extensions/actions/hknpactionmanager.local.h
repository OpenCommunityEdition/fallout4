#pragma once
#include "havok/source/physics/physics/extensions/actions/hknpactionmanager.h"

class hkVector4f;
class hknpWorld;
struct hknpBodyId;
struct hknpStepInput;

namespace `anonymous-namespace' {

class hknpActionManagerEx : public hknpActionManager {
public:
    void unsubscribeFromWorld();
    void onPreCollide(hknpWorld *, const hknpStepInput &);
    void onBodyDestroyed(hknpWorld *, hknpBodyId);
    void onWorldDestroyed(hknpWorld *);
    void onWorldShifted(hknpWorld *, const hkVector4f &);
private:
    hknpActionManagerEx();
};

}  // namespace `anonymous-namespace'
