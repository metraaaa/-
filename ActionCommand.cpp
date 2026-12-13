#include "ActionCommand.h"

ActionCommand& ActionCommand::operator=(const ActionCommand& other) {
    if (this != &other) {
        delete violationBackup;
        type = other.type;
        targetKey = other.targetKey;
        violationBackup = other.violationBackup ? other.violationBackup->clone() : nullptr;
        citizenBackup = other.citizenBackup;
        hasCitizenSync = other.hasCitizenSync;
        prevDeprivedState = other.prevDeprivedState;
    }
    return *this;
}

ActionType ActionCommand::getType() const { return type; }
const String& ActionCommand::getTargetKey() const { return targetKey; }
const Violation* ActionCommand::getViolationBackup() const { return violationBackup; }
const Citizen& ActionCommand::getCitizenBackup() const { return citizenBackup; }
bool ActionCommand::getHasCitizenSync() const { return hasCitizenSync; }
bool ActionCommand::getPrevDeprivedState() const { return prevDeprivedState; }
