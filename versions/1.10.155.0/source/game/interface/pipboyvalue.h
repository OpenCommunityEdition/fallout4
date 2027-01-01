#pragma once

class BSBinarySerializer;
class PipboyValue;
namespace Json { class Value; }

class PipboyValue {
public:
    enum SERIALIZATION_DATA_TYPE : unsigned char {
        SDT_BOOL,
        SDT_INT_8,
        SDT_UINT_8,
        SDT_INT_32,
        SDT_UINT_32,
        SDT_FLOAT,
        SDT_STRING,
        SDT_ARRAY,
        SDT_OBJECT,
    };
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame() { IsDirtyToGame = false; }
    virtual void Serialize(Json::Value &) const = 0;
    virtual void SerializeChanges(BSBinarySerializer &, bool);
protected:
    virtual PipboyValue::SERIALIZATION_DATA_TYPE GetType() const = 0;
private:
    PipboyValue(const PipboyValue &apparentValue);
public:
    PipboyValue(PipboyValue *apparentValue);
    unsigned int GetId() const;
    bool QIsDirtyToGame() const { return IsDirtyToGame; }
    bool QIsDirtyToCompanion() const { return IsDirtyToCompanion; }
protected:
    void ClearDirtyToCompanion() { IsDirtyToCompanion = false; }
    void SetDirty();
    void SetDirtyToGame();
    void SetDirtyToCompanion();
private:
    PipboyValue &operator=(const PipboyValue &);
    static unsigned int uiNextIdS;
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue *pParentValue;
};
