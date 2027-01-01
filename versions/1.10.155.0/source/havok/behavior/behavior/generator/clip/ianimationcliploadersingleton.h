#pragma once

namespace ClipGeneratorUserData {

enum ClipStatus {
    CS_UNINITIALIZED_OR_NOT_STREAMING,
    CS_QUERYSINGLETONFORBINDINGWITHTRIGGERS = 4,
    CS_LOADDYNAMICCLIP = 8,
    CS_SAVELOADDYNAMICCLIP = 16,
};

}  // namespace ClipGeneratorUserData
