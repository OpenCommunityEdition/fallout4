#pragma once

struct PathFollowerActionExecuteData;
struct PathFollowerActionPrepareData;
struct PathFollowerStateUpdateData;

struct PathFollowerActionPrepareData {
    PathFollowerActionPrepareData();
    float fSpeedAtNode;  // 0x0
};

struct PathFollowerActionExecuteData {
    PathFollowerActionExecuteData();
    float fNextParameter;  // 0x0
};

struct IPathFollowerAction {
    virtual ~IPathFollowerAction();
    virtual bool Init(const PathFollowerStateUpdateData &, float, float &);
    virtual bool Prepare(const PathFollowerStateUpdateData &, PathFollowerActionPrepareData &) = 0;
    virtual bool Execute(const PathFollowerStateUpdateData &, PathFollowerActionExecuteData &) = 0;
};
