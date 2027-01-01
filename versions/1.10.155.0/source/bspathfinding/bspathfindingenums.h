#pragma once

enum PATHING_MESSAGE_TYPE {
    PMT_UNDEF = -1,
    PMT_OK,
    PMT_ERROR,
};

enum RAYCAST_REQUEST_TYPE {
    RCRT_START,
    RCRT_GOAL,
    RCRT_NOMESH,
};
