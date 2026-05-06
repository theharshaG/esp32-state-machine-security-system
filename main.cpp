#include <Arduino.h>

#define IR_PIN 27
#define BUZZER 26
#define SIZE 5

int buffer[SIZE] = {0};
int indexPos = 0;

// timing
unsigned long lastTime = 0;
const int interval = 500;

// STATES
enum State {
    IDLE,
    MONITOR,
    ALERT,
    RESET
};

State currentState = IDLE;

void setup() {
    Serial.begin(115200);
    pinMode(IR_PIN, INPUT);
    pinMode(BUZZER, OUTPUT);
}

void loop() {

    unsigned long currentTime = millis();

    // run every 500ms
    if (currentTime - lastTime >= interval) {

        lastTime = currentTime;

        // 🔥 FIXED SENSOR
        int raw = digitalRead(IR_PIN);
        int value = !raw;

        // store in buffer
        buffer[indexPos] = value;
        indexPos = (indexPos + 1) % SIZE;

        // count motion
        int count = 0;
        for (int i = 0; i < SIZE; i++) {
            if (buffer[i] == 1) count++;
        }

        // STATE MACHINE
        switch (currentState) {

            case IDLE:
                digitalWrite(BUZZER, LOW);
                if (count >= 2) currentState = MONITOR;
                break;

            case MONITOR:
                if (count >= 4) currentState = ALERT;
                else if (count == 0) currentState = IDLE;
                break;

            case ALERT:
                digitalWrite(BUZZER, HIGH);
                Serial.println("⚠️ ALERT TRIGGERED");
                if (count <= 1) currentState = RESET;
                break;

            case RESET:
                digitalWrite(BUZZER, LOW);
                if (count == 0) currentState = IDLE;
                break;
        }

        Serial.print("State: ");
        Serial.print(currentState);
        Serial.print(" | Count: ");
        Serial.println(count);
    }

    // 🔥 CPU is FREE here (can add more tasks later)
}
