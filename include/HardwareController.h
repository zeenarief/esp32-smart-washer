#ifndef HARDWARE_CONTROLLER_H
#define HARDWARE_CONTROLLER_H

#include <Arduino.h>

enum WasherState { IDLE, WASHING, SPINNING };
enum WashPhase { WASH_CW, PAUSE_1, WASH_CCW, PAUSE_2 };

class HardwareController {
private:
    WasherState currentState;
    WashPhase currentPhase;

    unsigned long stateStartTime;
    unsigned long phaseStartTime;
    unsigned long targetDurationMs; // Total durasi cuci/peras

    // Konstanta ritme putaran cuci
    const unsigned long durationCW = 5000;   // Putar Kanan 5 detik
    const unsigned long durationPause = 2000; // Jeda 2 detik
    const unsigned long durationCCW = 5000;  // Putar Kiri 5 detik

    void handleWashingLogic();
    void handleSpinningLogic();
    void stopAllRelays();

public:
    HardwareController();
    void init();
    void update(); // Dipanggil terus menerus di loop()

    void startWash(int durationMinutes);
    void startSpin(int durationMinutes);
    void stop();

    WasherState getState();
    int getRemainingTimeSeconds();
};

#endif