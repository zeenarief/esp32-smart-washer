#include "HardwareController.h"
#include "Config.h"

HardwareController::HardwareController() {
    currentState = IDLE;
    currentPhase = WASH_CW;
}

void HardwareController::init() {
    pinMode(PIN_RELAY_WASH_POWER, OUTPUT);
    pinMode(PIN_RELAY_WASH_DIR, OUTPUT);
    pinMode(PIN_RELAY_SPIN_POWER, OUTPUT);
    stopAllRelays();
}

void HardwareController::stopAllRelays() {
    digitalWrite(PIN_RELAY_WASH_POWER, RELAY_OFF);
    digitalWrite(PIN_RELAY_WASH_DIR, RELAY_OFF);
    digitalWrite(PIN_RELAY_SPIN_POWER, RELAY_OFF);
}

void HardwareController::startWash(int durationMinutes) {
    targetDurationMs = durationMinutes * 60000UL;
    stateStartTime = millis();
    phaseStartTime = millis();
    currentState = WASHING;
    currentPhase = WASH_CW;
    Serial.println("Memulai proses Cuci...");
}

void HardwareController::startSpin(int durationMinutes) {
    targetDurationMs = durationMinutes * 60000UL;
    stateStartTime = millis();
    currentState = SPINNING;
    digitalWrite(PIN_RELAY_SPIN_POWER, RELAY_ON);
    Serial.println("Memulai proses Peras...");
}

void HardwareController::stop() {
    currentState = IDLE;
    stopAllRelays();
    Serial.println("Mesin dihentikan paksa.");
}

void HardwareController::update() {
    if (currentState == IDLE) return;

    // Cek apakah total waktu sudah habis
    if (millis() - stateStartTime >= targetDurationMs) {
        stop();
        Serial.println("Siklus selesai.");
        return;
    }

    if (currentState == WASHING) {
        handleWashingLogic();
    } else if (currentState == SPINNING) {
        handleSpinningLogic();
    }
}

void HardwareController::handleWashingLogic() {
    unsigned long elapsedPhase = millis() - phaseStartTime;

    switch (currentPhase) {
        case WASH_CW:
            digitalWrite(PIN_RELAY_WASH_DIR, RELAY_OFF); // Set arah Kanan
            digitalWrite(PIN_RELAY_WASH_POWER, RELAY_ON); // Nyalakan motor
            if (elapsedPhase >= durationCW) {
                currentPhase = PAUSE_1;
                phaseStartTime = millis();
            }
            break;

        case PAUSE_1:
            digitalWrite(PIN_RELAY_WASH_POWER, RELAY_OFF); // Matikan motor
            if (elapsedPhase >= durationPause) {
                currentPhase = WASH_CCW;
                phaseStartTime = millis();
            }
            break;

        case WASH_CCW:
            digitalWrite(PIN_RELAY_WASH_DIR, RELAY_ON); // Set arah Kiri
            digitalWrite(PIN_RELAY_WASH_POWER, RELAY_ON); // Nyalakan motor
            if (elapsedPhase >= durationCCW) {
                currentPhase = PAUSE_2;
                phaseStartTime = millis();
            }
            break;

        case PAUSE_2:
            digitalWrite(PIN_RELAY_WASH_DIR, RELAY_OFF);
            digitalWrite(PIN_RELAY_WASH_POWER, RELAY_OFF); // Matikan motor
            if (elapsedPhase >= durationPause) {
                currentPhase = WASH_CW; // Ulangi siklus
                phaseStartTime = millis();
            }
            break;
    }
}

void HardwareController::handleSpinningLogic() {
    // Spin hanya berputar satu arah, jadi cukup biarkan Relay Spin ON
    // yang sudah di-set di fungsi startSpin()
}

WasherState HardwareController::getState() {
    return currentState;
}

int HardwareController::getRemainingTimeSeconds() {
    if (currentState == IDLE) return 0;

    unsigned long elapsed = millis() - stateStartTime;

    // Keamanan ekstra: Jika waktu sudah lewat, pastikan tidak mengembalikan nilai minus
    if (elapsed >= targetDurationMs) return 0;

    unsigned long remainingMs = targetDurationMs - elapsed;

    // Bagi 1000 untuk mendapatkan detik murni (tanpa pembulatan ke atas)
    return (int)(remainingMs / 1000UL);
}