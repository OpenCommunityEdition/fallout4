#pragma once

enum hkpBufferSize {
    HK_SHAPE_BUFFER_SIZE = 512,
};

struct hkpShapeBufferStorage {
    char m_storage[512];
};
