# Punch Signal Dataset Recorder

เครื่องมือสำหรับเก็บ Dataset สัญญาณการต่อยจาก IMU และไมโครโฟน ผ่านเว็บเบราว์เซอร์ โดยรองรับทั้ง Arduino Nano 33 BLE และ Arduino UNO Q + Modulino Movement ในรูปแบบ Serial output เดียวกัน เพื่อให้ใช้หน้าเว็บเดียวกันในการบันทึกข้อมูลได้

โปรเจกต์นี้ออกแบบสำหรับการทดลองติด IMU 1 ตัว แล้วย้ายตำแหน่งติดตั้งไปตามจุดต่าง ๆ ของร่างกายทีละครั้ง จากนั้นบันทึกข้อมูลเป็น CSV/JSON พร้อมรูปภาพ signal overview สำหรับใช้ดูย้อนหลัง วิเคราะห์ หรือเตรียมเทรนโมเดลตรวจจับท่าต่อย

## Features

- อ่าน IMU ผ่าน Web Serial API
- อ่านไมโครโฟนผ่าน Web Audio API
- แสดง signal แบบ real time ในหน้าเว็บ
- รองรับโหมดบันทึก 2 แบบ:
  - Single Trial: บันทึกหนึ่งช่วงสั้น ๆ
  - Rhythm Reps: ให้ผู้ทดสอบต่อย/พักตามจังหวะ เช่น 50 ครั้ง
- เลือกตำแหน่ง sensor ก่อนบันทึก:
  - Right Hand
  - Waist
  - Right Foot
- บันทึกข้อมูลเป็น `.csv` และ `.json`
- บันทึกรูป signal เป็น `.png` แยก IMU และ microphone
- ใช้ schema เดียวกันทั้ง Nano 33 BLE และ UNO Q

## Project Structure

```text
Record_Dataset_5point/
├── index.html
├── server.py
├── run_recorder.bat
├── run_recorder.ps1
├── platformio.ini
├── src/
│   └── main.cpp
├── nano33ble_recorder_firmware/
│   └── nano33ble_recorder_firmware.ino
├── uno_q_modulino_movement_firmware/
│   └── uno_q_modulino_movement_firmware.ino
├── data_record/
│   └── .gitkeep
└── Signal_Data/
    └── .gitkeep
```

## Hardware

### Option 1: Arduino Nano 33 BLE

ใช้ IMU บนบอร์ดผ่าน `Arduino_LSM9DS1`

ข้อมูลที่ส่ง:

- Accelerometer: `ax_g`, `ay_g`, `az_g`
- Gyroscope: `gx_dps`, `gy_dps`, `gz_dps`
- Magnetometer: `mx_uT`, `my_uT`, `mz_uT`
- Heading: `heading_deg`

### Option 2: Arduino UNO Q + Modulino Movement

ใช้ Modulino Movement ผ่าน `Arduino_Modulino`

ข้อมูลที่ส่ง:

- Accelerometer: `ax_g`, `ay_g`, `az_g`
- Gyroscope: `gx_dps`, `gy_dps`, `gz_dps`

หมายเหตุ: Modulino Movement ไม่มี magnetometer ดังนั้น firmware จะส่งค่า `mx_uT`, `my_uT`, `mz_uT`, `heading_deg` เป็น `0` เพื่อรักษารูปแบบข้อมูลให้ตรงกับ Nano 33 BLE

## Serial Format

ทุก firmware ต้องส่ง format นี้:

```text
READY,device_name,50,ax_g,ay_g,az_g,gx_dps,gy_dps,gz_dps,mx_uT,my_uT,mz_uT,heading_deg
DATA,seq,millis,ax,ay,az,gx,gy,gz,mx,my,mz,heading
```

ตัวอย่าง:

```text
READY,Record_Dataset_5point,50,ax_g,ay_g,az_g,gx_dps,gy_dps,gz_dps,mx_uT,my_uT,mz_uT,heading_deg
DATA,0,31976,0.498291,-0.107300,2.498047,38.757324,-227.539062,46.081543,0.341797,-41.052246,-40.332031,270.48
```

หน้าเว็บจะ parse เฉพาะบรรทัดที่ขึ้นต้นด้วย `READY` หรือ `DATA` เท่านั้น

## Run Recorder

เปิดโปรแกรมด้วยคำสั่ง:

```powershell
cd C:\NanoAccerometerSignal\nano\Record_Dataset_5point
.\run_recorder.bat
```

สคริปต์จะเปิด local server และเปิดหน้าเว็บ:

```text
http://127.0.0.1:8010/index.html
```

แนะนำให้ใช้ Chrome หรือ Edge เพราะต้องใช้ Web Serial API

## Upload Firmware

### Nano 33 BLE ผ่าน Arduino CLI

```powershell
cd C:\NanoAccerometerSignal\nano\Record_Dataset_5point

arduino-cli lib install Arduino_LSM9DS1
arduino-cli compile --fqbn arduino:mbed_nano:nano33ble .\nano33ble_recorder_firmware
arduino-cli upload -p COM4 --fqbn arduino:mbed_nano:nano33ble .\nano33ble_recorder_firmware
```

เปลี่ยน `COM4` ให้ตรงกับ port ที่เครื่องเห็นจริง

### Nano 33 BLE ผ่าน PlatformIO

```powershell
cd C:\NanoAccerometerSignal\nano\Record_Dataset_5point
python -m platformio run -t upload --upload-port COM4
```

### UNO Q + Modulino Movement ผ่าน Arduino CLI

```powershell
cd C:\NanoAccerometerSignal\nano\Record_Dataset_5point

arduino-cli core install arduino:zephyr
arduino-cli lib install Arduino_Modulino
arduino-cli lib install Arduino_RouterBridge
arduino-cli compile --fqbn arduino:zephyr:unoq:link_mode=static .\uno_q_modulino_movement_firmware
arduino-cli upload -p COM3 --fqbn arduino:zephyr:unoq:link_mode=static .\uno_q_modulino_movement_firmware
```

เปลี่ยน `COM3` ให้ตรงกับ port ของ UNO Q

## How To Collect Data

1. ติด IMU ให้แน่นกับจุดที่ต้องการเก็บข้อมูล
2. เปิดเว็บ recorder
3. กด `Connect` แล้วเลือก Serial port ของบอร์ด
4. กด `Connect Mic` แล้วเลือก/อนุญาต microphone
5. กรอก `Subject ID`
6. เลือก `Hand`
7. เลือก `Sensor Point`
8. เลือก label เช่น `normal`, `jab`, `hook`, `uppercut`, `overhand`, `no_punch`
9. เลือก record mode
10. กด `Record`
11. เมื่อจบ trial กด `Save`

## Recommended Dataset Protocol

เก็บข้อมูลแยกตาม sensor point โดยย้าย sensor ทีละจุด:

```text
right_hand -> waist -> right_foot
```

สำหรับแต่ละจุดควรเก็บ:

- Baseline หรือ normal/rest state
- ท่าต่อยจริง
- ท่าเคลื่อนไหวที่ไม่ใช่การต่อย เช่น ขยับแขน เดินเบา ๆ หมุนตัว หรือ guard stance

ตัวอย่าง protocol สำหรับ rhythm mode:

```text
Subject: S01
Sensor Point: right_hand
Label: hook
Target Reps: 50
Punch Duration: 1.0 s
Rest Duration: 1.0 s
```

แนวคิดคือให้ผู้ทดสอบต่อยตามจังหวะที่หน้าเว็บแสดง จนครบจำนวน reps ที่กำหนด แล้วบันทึก trial เดียวที่มี metadata ของแต่ละ rep

## Sensor Point Policy

ค่า signal ดิบจาก sensor จะไม่ถูก scale, normalize, filter หรือเปลี่ยนสูตรตามตำแหน่งติดตั้ง

ตำแหน่ง sensor เช่น `right_hand`, `waist`, `right_foot` เป็น metadata เท่านั้น เพื่อบอกว่าการบันทึกครั้งนั้นติด IMU ไว้ที่จุดใด

หลักการนี้ช่วยให้วิเคราะห์ภายหลังได้ว่า pattern ของสัญญาณต่างกันอย่างไรระหว่างตำแหน่งติดตั้ง โดยไม่ทำให้ raw signal ถูกเปลี่ยนตั้งแต่ตอนบันทึก

## Output Files

เมื่อกด Save โปรแกรมจะบันทึก:

```text
data_record/<trial_id>.csv
data_record/<trial_id>.json
Signal_Data/<trial_id>_imu_signal.png
Signal_Data/<trial_id>_mic_signal.png
```

ไฟล์ dataset จริงใน `data_record/` และรูปใน `Signal_Data/` ถูก ignore ใน Git เพื่อป้องกันการ push ข้อมูลทดลองขึ้น repository โดยไม่ตั้งใจ

## CSV Columns

```text
schema_version,trial_id,created_at,subject_id,hand,sensor_location,label,trial_index,
record_mode,target_reps,rep_index,phase,phase_elapsed_ms,phase_duration_ms,
sample_index,device_sequence,device_timestamp_ms,record_elapsed_ms,host_timestamp_iso,
ax_g,ay_g,az_g,gx_dps,gy_dps,gz_dps,mx_uT,my_uT,mz_uT,heading_deg,
mic_rms,mic_peak,mic_db,mic_clip,sample_rate_hz,quality_flag,notes
```

## Column Groups

| Group | Columns | Meaning |
| --- | --- | --- |
| Metadata | `schema_version`, `trial_id`, `created_at`, `subject_id`, `hand`, `sensor_location`, `label`, `trial_index` | ระบุผู้ทดลอง ตำแหน่ง sensor label และเวลาที่สร้าง trial |
| Record mode | `record_mode`, `target_reps`, `rep_index`, `phase`, `phase_elapsed_ms`, `phase_duration_ms` | ระบุว่าเป็น single/rhythm และบอกสถานะ rep/phase ของแต่ละ sample |
| Time/index | `sample_index`, `device_sequence`, `device_timestamp_ms`, `record_elapsed_ms`, `host_timestamp_iso` | ใช้เรียงลำดับและ sync เวลาระหว่าง device/browser |
| IMU acceleration | `ax_g`, `ay_g`, `az_g` | ความเร่ง 3 แกน หน่วย g |
| IMU gyroscope | `gx_dps`, `gy_dps`, `gz_dps` | ความเร็วเชิงมุม 3 แกน หน่วย degrees/second |
| Magnetometer/heading | `mx_uT`, `my_uT`, `mz_uT`, `heading_deg` | สนามแม่เหล็กและ heading; UNO Q + Modulino Movement จะเป็น 0 |
| Microphone envelope | `mic_rms`, `mic_peak`, `mic_db`, `mic_clip` | envelope ของเสียงที่ align กับ IMU row ไม่ใช่ raw WAV |
| Quality/notes | `sample_rate_hz`, `quality_flag`, `notes` | ข้อมูลคุณภาพ trial และ note จากผู้บันทึก |

## Column Meaning

| Column | Meaning |
| --- | --- |
| `schema_version` | เวอร์ชัน schema ของ dataset |
| `trial_id` | ID ของ trial และชื่อไฟล์หลัก |
| `created_at` | เวลาเริ่มสร้าง trial config ใน browser |
| `subject_id` | ID ผู้ทดลอง เช่น `S01` |
| `hand` | มือที่เลือก เช่น `right`, `left` |
| `sensor_location` | จุดติด sensor เช่น `right_hand`, `waist`, `right_foot` |
| `label` | label ของท่าที่เก็บ เช่น `normal`, `jab`, `hook`, `uppercut`, `overhand`, `no_punch` |
| `trial_index` | ลำดับ trial ที่กรอกใน UI |
| `record_mode` | `single` หรือ `rhythm` |
| `target_reps` | จำนวน reps เป้าหมายใน rhythm mode |
| `rep_index` | rep ปัจจุบันของ sample |
| `phase` | `countdown`, `punch`, `rest`, หรือ `single` |
| `phase_elapsed_ms` | เวลาที่ผ่านไปใน phase ปัจจุบัน |
| `phase_duration_ms` | ความยาว phase ที่ตั้งค่าไว้ |
| `sample_index` | index ของ row ใน trial |
| `device_sequence` | sequence number จาก firmware |
| `device_timestamp_ms` | เวลา `millis()` จาก microcontroller |
| `record_elapsed_ms` | เวลาที่ผ่านไปหลังจากกด Record ฝั่ง browser |
| `host_timestamp_iso` | timestamp ของเครื่องคอมพิวเตอร์ที่รับ sample |
| `ax_g`, `ay_g`, `az_g` | acceleration 3 แกน หน่วย g |
| `gx_dps`, `gy_dps`, `gz_dps` | gyroscope 3 แกน หน่วย degrees/second |
| `mx_uT`, `my_uT`, `mz_uT` | magnetic field 3 แกน หน่วย microtesla |
| `heading_deg` | heading angle จาก magnetometer X/Y |
| `mic_rms` | RMS amplitude ของ microphone |
| `mic_peak` | peak amplitude ของ microphone |
| `mic_db` | ค่า dB relative จาก `mic_rms` |
| `mic_clip` | `1` ถ้าเสียงใกล้ clipping, ไม่งั้น `0` |
| `sample_rate_hz` | sample rate เป้าหมายของ IMU ปัจจุบันคือ 50 Hz |
| `quality_flag` | สถานะคุณภาพ trial ปัจจุบัน default เป็น `valid` |
| `notes` | note จากผู้บันทึก |

## Using The Data

ข้อมูลที่ได้สามารถนำไปใช้ได้หลายแบบ:

- plot signal เพื่อดู pattern ของแต่ละท่าต่อย
- segment signal ตาม `rep_index` และ `phase`
- extract features เช่น peak acceleration, gyro magnitude, punch duration, impact timing
- train model แยก `normal` vs `punch`
- train model แยกชนิดท่า เช่น `jab`, `hook`, `uppercut`
- เปรียบเทียบตำแหน่ง sensor ว่าจุดไหนให้ signal ชัดที่สุด
- sync microphone peak กับ IMU peak เพื่อหา timing ของ impact

ตัวอย่าง load CSV ด้วย pandas:

```python
import pandas as pd

df = pd.read_csv("data_record/S01_right_right_hand_hook_rhythm_001.csv")
df["acc_mag"] = (df["ax_g"]**2 + df["ay_g"]**2 + df["az_g"]**2) ** 0.5
df["gyro_mag"] = (df["gx_dps"]**2 + df["gy_dps"]**2 + df["gz_dps"]**2) ** 0.5

reps = df[df["phase"] == "punch"].groupby("rep_index")
features = reps.agg({
    "acc_mag": ["max", "mean"],
    "gyro_mag": ["max", "mean"],
    "mic_peak": "max",
})
```

## Troubleshooting

### Connect แล้ว Record ไม่พร้อม

- ตรวจว่าเลือก COM port ถูกตัว
- Nano 33 BLE อาจเป็น `COM4`
- UNO Q อาจเป็น `COM3`
- กด Disconnect แล้ว Connect ใหม่หลังสลับบอร์ด

### Signal ไม่ขึ้น

ตรวจ Serial ว่า firmware ส่ง `READY` และ `DATA` หรือไม่ ถ้าส่งเป็นตัวเลขดิบหรือ JSON เก่า หน้าเว็บจะไม่ parse

### ใช้ UNO Q แล้ว magnetometer เป็น 0

เป็นพฤติกรรมปกติของ Modulino Movement เพราะ sensor มี accelerometer และ gyroscope แต่ไม่มี magnetometer

### Browser ไม่เห็น Serial

ใช้ Chrome หรือ Edge และเปิดผ่าน local server ไม่ใช่เปิดไฟล์ `index.html` ตรง ๆ

## Privacy

Dataset จริงและรูป signal overview ไม่ถูก commit ขึ้น GitHub โดยค่าเริ่มต้น เพราะถูก ignore ผ่าน `.gitignore`

ถ้าต้องการแชร์ dataset ให้ตรวจสอบข้อมูลส่วนบุคคล เช่น subject ID, notes และ metadata ก่อนเสมอ
