#pragma once
#include "String.h"
#include "Violation.h"
#include "Citizen.h"

enum class ActionType {
    ADD_VIOLATION,
    EDIT_VIOLATION,
    DELETE_VIOLATION,
    ADD_CITIZEN,
    EDIT_CITIZEN,
    DELETE_CITIZEN
};

class ActionCommand {
private:
    ActionType type;
    String targetKey;
    Violation* violationBackup;
    Citizen citizenBackup;
    bool hasCitizenSync;
    bool prevDeprivedState;

public:
    ActionCommand()
        : type(ActionType::ADD_VIOLATION), targetKey(""), violationBackup(nullptr),
        hasCitizenSync(false), prevDeprivedState(false) {
    }

    ActionCommand(ActionType actType, const String& key, const Violation* vBackup,
        const Citizen& cBackup, bool syncDeprived = false, bool prevDeprived = false)
        : type(actType), targetKey(key),
        violationBackup(vBackup ? vBackup->clone() : nullptr),
        citizenBackup(cBackup), hasCitizenSync(syncDeprived), prevDeprivedState(prevDeprived) {
    }

    ActionCommand(const ActionCommand& other)
        : type(other.type), targetKey(other.targetKey),
        violationBackup(other.violationBackup ? other.violationBackup->clone() : nullptr),
        citizenBackup(other.citizenBackup), hasCitizenSync(other.hasCitizenSync),
        prevDeprivedState(other.prevDeprivedState) {
    }

    ~ActionCommand() {
        delete violationBackup;
    }

    ActionCommand& operator=(const ActionCommand& other);

    ActionType getType() const;
    const String& getTargetKey() const;
    const Violation* getViolationBackup() const;
    const Citizen& getCitizenBackup() const;
    bool getHasCitizenSync() const;
    bool getPrevDeprivedState() const;
};
