#pragma once

// The assertions of the SDK are in every build. They name the original's file, which each header gives in BNET_FILE, and line.
#define BNET_ASSERT(line, condition, message) \
    do { \
        const bool result_bnet_assert_internal = (condition); \
        if (!result_bnet_assert_internal && bnet::_impl::OnAssertFail(#condition, message, BNET_FILE, line)) \
            __debugbreak(); \
    } while (0)

namespace bnet {

namespace _impl {

bool OnAssertFail(const char *pCondition, const char *pMessage, const char *pFile, int line);

}  // namespace _impl

}  // namespace bnet
