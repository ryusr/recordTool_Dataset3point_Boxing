# Punch Signal Dataset Recorder

A tool for collecting punching-signal datasets from an IMU and microphone through a web browser. It supports both Arduino Nano 33 BLE and Arduino UNO Q + Modulino Movement using a unified serial output format, allowing the same web interface to record data from either device.

This project is designed for experiments using a single IMU that can be moved between different body locations. Data can be saved as CSV/JSON along with signal overview images for later analysis, visualization, or model training.

## Features

- Read IMU data via Web Serial API
- Read microphone data via Web Audio API
- Real-time signal visualization
- Two recording modes:
  - Single Trial
  - Rhythm Reps
- Sensor location selection:
  - Right Hand
  - Waist
  - Right Foot
- Export data as `.csv` and `.json`
- Save IMU and microphone signal plots as `.png`
- Shared schema for Nano 33 BLE and UNO Q

## Hardware

### Option 1: Arduino Nano 33 BLE

Uses the onboard IMU through `Arduino_LSM9DS1`.

Provided data:
- Accelerometer: `ax_g`, `ay_g`, `az_g`
- Gyroscope: `gx_dps`, `gy_dps`, `gz_dps`
- Magnetometer: `mx_uT`, `my_uT`, `mz_uT`
- Heading: `heading_deg`

### Option 2: Arduino UNO Q + Modulino Movement

Uses Modulino Movement through `Arduino_Modulino`.

Provided data:
- Accelerometer: `ax_g`, `ay_g`, `az_g`
- Gyroscope: `gx_dps`, `gy_dps`, `gz_dps`

Note: Modulino Movement does not include a magnetometer. Therefore, `mx_uT`, `my_uT`, `mz_uT`, and `heading_deg` are transmitted as `0` to maintain schema compatibility.

## Serial Format

All firmware must send:

```text
READY,device_name,50,ax_g,ay_g,az_g,gx_dps,gy_dps,gz_dps,mx_uT,my_uT,mz_uT,heading_deg
DATA,seq,millis,ax,ay,az,gx,gy,gz,mx,my,mz,heading
```

The web application only parses lines beginning with `READY` or `DATA`.

## How to Collect Data

1. Attach the IMU securely.
2. Open the recorder web page.
3. Click `Connect` and select the board serial port.
4. Click `Connect Mic` and grant microphone access.
5. Enter `Subject ID`.
6. Select `Hand`.
7. Select `Sensor Point`.
8. Choose a label such as `normal`, `jab`, `hook`, `uppercut`, `overhand`, or `no_punch`.
9. Select a recording mode.
10. Click `Record`.
11. Click `Save` after the trial is finished.

## Recommended Dataset Protocol

Move the sensor one location at a time:

```text
right_hand -> waist -> right_foot
```

For each location, collect:

- Baseline / resting state
- Real punch actions
- Non-punch movements (walking, arm motion, turning, guard stance, etc.)

Example rhythm protocol:

```text
Subject: S01
Sensor Point: right_hand
Label: hook
Target Reps: 50
Punch Duration: 1.0 s
Rest Duration: 1.0 s
```

## Sensor Point Policy

Raw sensor signals are not scaled, normalized, filtered, or transformed based on sensor placement.

Locations such as `right_hand`, `waist`, and `right_foot` are stored only as metadata. This preserves the original signal and allows later analysis of differences between mounting locations.

## Output Files

```text
data_record/<trial_id>.csv
data_record/<trial_id>.json
Signal_Data/<trial_id>_imu_signal.png
Signal_Data/<trial_id>_mic_signal.png
```

Dataset files and generated images are ignored by Git to prevent accidental uploads.

## CSV Columns

The dataset contains metadata, timing information, IMU measurements, microphone features, and quality annotations.

Key groups:

- Metadata
- Record Mode
- Time / Index
- IMU Acceleration
- IMU Gyroscope
- Magnetometer / Heading
- Microphone Envelope
- Quality / Notes

## Using the Data

Possible use cases:

- Visualize signal patterns
- Segment signals by `rep_index` and `phase`
- Extract features such as peak acceleration, gyro magnitude, punch duration, and impact timing
- Train binary punch detection models
- Train punch-type classification models (`jab`, `hook`, `uppercut`, etc.)
- Compare sensor locations
- Synchronize microphone peaks with IMU peaks to estimate impact timing

## Troubleshooting

### Connected but Recording Is Not Ready

- Verify the correct COM port.
- Nano 33 BLE may appear as `COM4`.
- UNO Q may appear as `COM3`.
- Disconnect and reconnect after changing boards.

### No Signal Displayed

Ensure the firmware is transmitting `READY` and `DATA` messages. Legacy JSON or raw-number formats will not be parsed.

### Magnetometer Values Are Zero on UNO Q

This is expected because Modulino Movement provides only an accelerometer and gyroscope.

### Browser Cannot Detect Serial Device

Use Chrome or Edge and launch through a local server instead of opening `index.html` directly.

## Privacy

By default, datasets and generated signal images are excluded from GitHub via `.gitignore`.

Before sharing data, review personal information such as Subject IDs, notes, and metadata.

