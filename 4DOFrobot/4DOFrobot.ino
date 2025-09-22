#include <Servo.h>

Servo servos[4];
float angles[4] = {0, 0, 0, 0};

const int MAX_POINTS = 50;
int savedPoints[MAX_POINTS][4];
int pointCount = 0;

volatile bool stopRequested = false;

void setup() {
  Serial.begin(9600);
  servos[0].attach(10);
  servos[1].attach(11);
  servos[2].attach(12);
  servos[3].attach(13);
}

void smoothMove(Servo &servo, float &currentAngle, float targetAngle) {
  if (targetAngle == currentAngle) return;

  float step = (targetAngle > currentAngle) ? 0.5 : -0.5;
  for (float pos = currentAngle; (step > 0) ? pos < targetAngle : pos > targetAngle; pos += step) {
    if (stopRequested) return;
    servo.write((int)pos);
    delay(15);
  }
  servo.write((int)targetAngle);
  currentAngle = targetAngle;
}

void immediateMove(Servo &servo, float &currentAngle, int targetAngle) {
  if (targetAngle < 0 || targetAngle > 180) return;
  servo.write(targetAngle);
  currentAngle = targetAngle;
}

void runAllSavedPoints(int loopCount) {
  if (pointCount == 0) {
    Serial.println("==> CHUA CO DIEM NAO DUOC LUU");
    return;
  }

  stopRequested = false;

  for (int loop = 0; loop < loopCount; loop++) {
    if (stopRequested) return;

    Serial.print("==> BAT DAU CHU TRINH "); Serial.println(loop + 1);
    for (int p = 0; p < pointCount; p++) {
      if (stopRequested) return;

      Serial.print("  -> DIEM "); Serial.println(p + 1);
      for (int i = 0; i < 4; i++) {
        if (stopRequested) return;
        Serial.print("    Q"); Serial.print(i + 1);
        Serial.print(": "); Serial.print(angles[i]);
        Serial.print(" -> "); Serial.println(savedPoints[p][i]);
        smoothMove(servos[i], angles[i], savedPoints[p][i]);
        delay(200);
      }
    }
  }

  Serial.println("==> DA HOAN TAT CHU TRINH");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    if (cmd == "STOP") {
      stopRequested = true;
      Serial.println("==> DA DUNG");
    }

    else if (cmd.startsWith("S") && cmd.charAt(2) == ':') {
      int servo = cmd.substring(1, 2).toInt() - 1;
      int angle = cmd.substring(3).toInt();
      if (servo >= 0 && servo < 4 && angle >= 0 && angle <= 180) {
        stopRequested = true;
        immediateMove(servos[servo], angles[servo], angle);
        Serial.print("Q"); Serial.print(servo + 1);
        Serial.print(" -> "); Serial.println(angle);
      } else {
        Serial.println("ERROR");
      }
    }

    else if (cmd == "SAVE") {
      if (pointCount < MAX_POINTS) {
        for (int i = 0; i < 4; i++) {
          savedPoints[pointCount][i] = angles[i];
        }
        pointCount++;
        Serial.print("==> Da luu diem "); Serial.println(pointCount);
      } else {
        Serial.println("==> TOI DA 50 DIEM");
      }
    }

    else if (cmd == "CLEAR") {
      if (pointCount > 0) {
        pointCount--;
        Serial.print("==> XOA DIEM "); Serial.println(pointCount + 1);
      } else {
        Serial.println("==> KHONG CON DIEM NAO");
      }
    }

    else if (cmd.startsWith("RUN:")) {
      int loopCount = cmd.substring(4).toInt();
      if (loopCount <= 0) loopCount = 1;
      Serial.print("==> CHAY "); Serial.print(loopCount); Serial.println(" LAN");
      runAllSavedPoints(loopCount);
    }
  }
}
