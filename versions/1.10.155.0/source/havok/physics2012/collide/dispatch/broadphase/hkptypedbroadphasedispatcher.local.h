#pragma once

union hkKeyHandleUnion {
    union {
        unsigned int m_handleId[2];
        unsigned __int64 m_key;
    };
};
