/*
 * Capacitive level sensor firmware
 * -------------------------------------------------------------------------
 * Reads a TI FDC1004 capacitance-to-digital converter (ProtoCentral breakout)
 * over I2C and streams capacitance as CSV over the serial port. The CSV is
 * meant to be pasted into Excel for the calibration / static-characteristic
 * analysis described in the lab manual (docs/Lab Manual.pdf, section D).
 *
 * Wiring (Arduino Uno, per manual table -- sensor is on CIN1 = channel 1):
 *   FDC1004 VCC  -> 5V
 *   FDC1004 GND  -> GND
 *   FDC1004 SDA  -> A4
 *   FDC1004 SCL  -> A5
 *   FDC1004 CIN1 -> sensor terminal 2   (sensor terminal 1 -> GND)
 *
 * Serial commands (115200 baud):
 *   z  zero / tare: use the current reading as the baseline (manual step D2a)
 *   r  reset the baseline to 0 (stream raw picofarads again)
 *
 * Each CSV row carries the current (tared) reading and a running average of the
 * last AVG_WINDOW samples to smooth out noise during calibration.
 *
 * On-device level math is intentionally omitted; the manual performs the
 * linear calibration and static-characteristic analysis in Excel.
 */

#include <Arduino.h>
#include <Wire.h>
#include <Protocentral_FDC1004.h>

// Sensor is wired to CIN1 in the manual's connection table.
static const fdc1004_channel_t SENSOR_CHANNEL = FDC1004_CHANNEL_1;

// Stream one sample roughly every 250 ms.
static const unsigned long SAMPLE_INTERVAL_MS = 250;

FDC1004 capSensor(FDC1004_RATE_100HZ);

// Tare offset in pF, subtracted from each reading. 0 = raw output.
static float baselinePf = 0.0f;

// Holds the most recent valid raw reading, used by the 'z' tare command.
static float lastRawPf = NAN;

// Ring buffer of the last AVG_WINDOW (tared) readings for the running average.
static const uint8_t AVG_WINDOW = 20;
static float avgBuf[AVG_WINDOW];
static uint8_t avgCount = 0;   // valid samples so far (caps at AVG_WINDOW)
static uint8_t avgHead = 0;    // next write position

// Push a value into the ring buffer and return the average of its contents.
static float pushRunningAverage(float value) {
    avgBuf[avgHead] = value;
    avgHead = (avgHead + 1) % AVG_WINDOW;
    if (avgCount < AVG_WINDOW) {
        avgCount++;
    }

    float sum = 0.0f;
    for (uint8_t i = 0; i < avgCount; i++) {
        sum += avgBuf[i];
    }
    return sum / avgCount;
}

// Discard the running-average history (e.g. after a tare/reset).
static void resetRunningAverage() {
    avgCount = 0;
    avgHead = 0;
}

static void haltWithError(const char *msg) {
    Serial.print(F("# ERROR: "));
    Serial.println(msg);
    Serial.println(F("# Check wiring and reset the board."));
    while (true) {
        delay(1000);
    }
}

void setup() {
    Serial.begin(115200);
    Wire.begin();

    if (!capSensor.begin()) {
        haltWithError("FDC1004 init failed");
    }
    if (!capSensor.isConnected()) {
        haltWithError("FDC1004 not responding on I2C");
    }

    Serial.println(F("# FDC1004 capacitive level sensor"));
    Serial.println(F("# commands: z=tare/zero, r=reset baseline"));
    // CSV header for Excel import.
    Serial.println(F("time_ms,capacitance_pf,avg20_pf"));
}

static void handleSerialCommand() {
    while (Serial.available() > 0) {
        char c = Serial.read();
        switch (c) {
            case 'z':
            case 'Z':
                if (!isnan(lastRawPf)) {
                    baselinePf = lastRawPf;
                    resetRunningAverage();
                    Serial.print(F("# tared: baseline = "));
                    Serial.print(baselinePf, 4);
                    Serial.println(F(" pF"));
                } else {
                    Serial.println(F("# tare ignored: no valid reading yet"));
                }
                break;
            case 'r':
            case 'R':
                baselinePf = 0.0f;
                resetRunningAverage();
                Serial.println(F("# baseline reset to 0 pF (raw output)"));
                break;
            default:
                // Ignore whitespace / unknown characters silently.
                break;
        }
    }
}

void loop() {
    static unsigned long lastSample = 0;

    handleSerialCommand();

    if (millis() - lastSample < SAMPLE_INTERVAL_MS) {
        return;
    }
    lastSample = millis();

    fdc1004_capacitance_t m = capSensor.getCapacitanceMeasurement(SENSOR_CHANNEL);

    if (isnan(m.capacitance_pf)) {
        Serial.print(millis());
        Serial.println(F(",NaN,NaN"));
        return;
    }

    lastRawPf = m.capacitance_pf;

    float tared = m.capacitance_pf - baselinePf;
    float avg = pushRunningAverage(tared);

    Serial.print(millis());
    Serial.print(',');
    Serial.print(tared, 4);
    Serial.print(',');
    Serial.println(avg, 4);
}
