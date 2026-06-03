#include <Arduino_Modulino.h>
#include <Arduino_RouterBridge.h>

const unsigned long SAMPLE_INTERVAL_US = 20000;  // 50 Hz
const int LED_PIN = LED_BUILTIN;

ModulinoMovement movement;

unsigned long lastSampleUs = 0;
uint32_t sequenceNumber = 0;

void printReady() {
  Monitor.println("READY,Record_Dataset_5point_UNO_Q_Modulino_Movement,50,ax_g,ay_g,az_g,gx_dps,gy_dps,gz_dps,mx_uT,my_uT,mz_uT,heading_deg");
}

void printData(float ax, float ay, float az, float gx, float gy, float gz) {
  Monitor.print("DATA,");
  Monitor.print(sequenceNumber++);
  Monitor.print(",");
  Monitor.print(millis());
  Monitor.print(",");
  Monitor.print(ax, 6);
  Monitor.print(",");
  Monitor.print(ay, 6);
  Monitor.print(",");
  Monitor.print(az, 6);
  Monitor.print(",");
  Monitor.print(gx, 6);
  Monitor.print(",");
  Monitor.print(gy, 6);
  Monitor.print(",");
  Monitor.print(gz, 6);
  Monitor.println(",0.000000,0.000000,0.000000,0.00");
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Monitor.begin(115200);
  while (!Monitor) {
    delay(100);
  }

  Modulino.begin();
  if (!movement.begin()) {
    Monitor.println("ERROR,Failed to initialize Modulino Movement");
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

  if (!movement.available()) {
    return;
  }

  if (!movement.update()) {
    return;
  }

  printData(
    movement.getX(),
    movement.getY(),
    movement.getZ(),
    movement.getRoll(),
    movement.getPitch(),
    movement.getYaw()
  );

  digitalWrite(LED_PIN, (sequenceNumber / 25) % 2);
}
