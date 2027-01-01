#pragma once

class TESForm;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    FormOrInventoryObj(unsigned __int64 ahObj);
    FormOrInventoryObj();
    TESForm * GetForm() const;
    TESObjectREFR * GetContainer() const;
    unsigned short GetUniqueID() const;
private:
    TESForm * pFormOrContainer;  // 0x0
    unsigned short usUniqueID;  // 0x8
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj(unsigned __int64 ahObj);
    RefrOrInventoryObj();
    TESObjectREFR * QReference() const;
    TESObjectREFR * QContainer() const;
    unsigned short QUniqueID() const;
private:
    TESObjectREFR * pRef;  // 0x0
    TESObjectREFR * pContainer;  // 0x8
    unsigned short usUniqueID;  // 0x10
};

}  // namespace GameScript
