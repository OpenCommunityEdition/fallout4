// @f4 0x140ec5560
// <lambda_c4e693f94b41be016a189691dccfc78b>::operator()   playercharacter.cpp:3681
#include "f4_common.h"

class DoorTeleportData;
class NiPoint3;
class TES;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
uint64_t lambda_c4e693f9_op_call(uint64_t *a1,uint8_t *a2);
class DoorTeleportData {
public:
    ::NiPoint3 const & GetTeleportPosition();
    ::TESObjectCELL * GetTeleportCell();
    ::TESWorldSpace * GetTeleportWorldSpace();
};
class TES {
public:
    bool ClearOldestBufferedCell();
    ::TESWorldSpace * GetWorldSpace() const;
    void PreloadWorld(::TESWorldSpace *, int, int, bool);
};
class TESObjectREFR {
public:
    ::DoorTeleportData * GetTeleport() const;
};

extern uint8_t * tes_f;

uint8_t lambda_419f76bc_op_call(uint64_t, uint8_t *);

uint64_t lambda_c4e693f9_op_call(uint64_t *a1,uint8_t *a2)
{
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *v5;
    float v6;
    float v7;

    if (*(char *)*a1 == '\0') {
        v1 = ((uint8_t *)(((::TESObjectREFR *)(a2))->GetTeleport()));
        v2 = ((uint8_t *)(((::DoorTeleportData *)(v1))->GetTeleportWorldSpace()));
        if (v2 != (uint8_t *)0x0) {
            v3 = ((uint8_t *)(((::TES *)(tes_f))->GetWorldSpace()));
            if (!((v3 == (uint8_t *)0x0) || (v3 = ((uint8_t *)(((::TES *)(tes_f))->GetWorldSpace())), v3 == v2))) {
                ((::TES *)(tes_f))->ClearOldestBufferedCell();
            }
            else {
                v1 = ((uint8_t *)(((::TESObjectREFR *)(a2))->GetTeleport()));
                v4 = ((uint8_t *)&(((::DoorTeleportData *)(v1))->GetTeleportPosition()));
                v7 = (float)(int)*(float *)(v4 + 4);
                if (!(0.0f <= *(float *)(v4 + 4) - v7)) {
                    v7 = v7 - 1.0f;
                }
                v6 = (float)(int)*(float *)v4;
                if (!(0.0f <= *(float *)v4 - v6)) {
                    v6 = v6 - 1.0f;
                }
                ((::TES *)(tes_f))->PreloadWorld((::TESWorldSpace *)(v2), (int)v6 >> 0xc, (int)v7 >> 0xc, false);
            }
            *(uint8_t *)*a1 = 1;
        }
    }
    v1 = ((uint8_t *)(((::TESObjectREFR *)(a2))->GetTeleport()));
    v5 = ((uint8_t *)(((::DoorTeleportData *)(v1))->GetTeleportCell()));
    lambda_419f76bc_op_call(a1[1],v5);
    return 1;
}
