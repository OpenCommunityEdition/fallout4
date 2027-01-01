#pragma once

inline hknpAddContactConstraintRangeCommand::hknpAddContactConstraintRangeCommand(hknpBodyId bodyId) : hknpInternalCommand(bodyId, CMD_ADD_CONSTRAINT_RANGE, sizeof(hknpAddContactConstraintRangeCommand)) {
    m_filterBits = 1;
}
