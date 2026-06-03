#include <Arduino_LSM9DS1.h>
#include <math.h>

const unsigned long SAMPLE_INTERVAL_US = 20000;  // 50 Hz
const int LED_PIN = LED_BUILTIN;

unsigned long lastSampleUs = 0;
uint32_t sequenceNumber = 0;

float headingDegrees(float mx, float my) {
  float heading = atan2(my, mx) * 180.0f / PI;
  if (heading < 0.0f) {
    heading += 360.0f;
  }
  return heading;
}

void printReady() {
  Serial.println("READY,Record_Dataset_5point,50,ax_g,ay_g,az_g,gx_dps,gy_dps,gz_dps,mx_uT,my_uT,mz_uT,heading_deg");
}

void printData(float ax, float ay, float az, float gx, float gy, float gz, float mx, float my, float mz) {
  Serial.print("DATA,");
  Serial.print(sequenceNumber++);
  Serial.print(",");
  Serial.print(millis());
  Serial.print(",");
  Serial.print(ax, 6);
  Serial.print(",");
  Serial.print(ay, 6);
  Serial.print(",");
  Serial.print(az, 6);
  Serial.print(",");
  Serial.print(gx, 6);
  Serial.print(",");
  Serial.print(gy, 6);
  Serial.print(",");
  Serial.print(gz, 6);
  Serial.print(",");
  Serial.print(mx, 6);
  Serial.print(",");
  Serial.print(my, 6);
  Serial.print(",");
  Serial.print(mz, 6);
  Serial.print(",");
  Serial.println(headingDegrees(mx, my), 2);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(115200);
  while (!Serial) {
  }

  if (!IMU.begin()) {
    Serial.println("ERROR,Failed to initialize Arduino_LSM9DS1");
    while (true) {
      digitalWrite(LED_PIN, !digitalRead(LED_PIN));
      delay(250);
    }
  }

  printReady();
}

void loop() {
  unsigned long nowUs = micros();
  if (nowUs - lastSampleUs < SAMPLE_INTERVAL_US) {
    return;
  }
  lastSampleUs = nowUs;

  if (!IMU.accelerationAvailable() || !IMU.gyroscopeAvailable()) {
    return;
  }

  float ax = 0.0f;
  float ay = 0.0f;
  float az = 0.0f;
  float gx = 0.0f;
  float gy = 0.0f;
  float gz = 0.0f;
  float mx = 0.0f;
  float my = 0.0f;
  float mz = 0.0f;

  IMU.readAcceleration(ax, ay, az);
  IMU.readGyroscope(gx, gy, gz);

  if (IMU.magneticFieldAvailable()) {
    IMU.readMagneticField(mx, my, mz);
  }

  printData(ax, ay, az, gx, gy, gz, mx, my, mz);
  digitalWrite(LED_PIN, (sequenceNumber / 25) % 2);
}
