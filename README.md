# Plant Monitor — مراقب النباتات الذكي

<div dir="rtl">

جهاز صغير يراقب رطوبة التربة لـ **5 نباتات** وحرارة ورطوبة الجو، ويسقي كل نبتة تلقائياً بمضخة صغيرة (اختياري)، ويتحكم فيه من تطبيق **Smart Life / Tuya**.
مبني على **ESP32-C3 SuperMini** وحزمة **TuyaOpen** (لغة C).

- 🌐 صفحة المشروع على الموقع: `LINK_WEBSITE_PAGE` *(يضاف لاحقاً)*
- ▶️ فيديو الشرح على يوتيوب: `LINK_YOUTUBE_VIDEO` *(يضاف لاحقاً)*

![اللوحة كاملة](docs/images/step5_complete.png)

## المميزات

- قراءة رطوبة التربة لـ 5 نباتات (0–100 ٪) بحساسات سعوية لا تصدأ.
- قراءة حرارة ورطوبة الجو بحساس DHT11.
- تنبيهات: تربة جافة، سقي زائد، عطل حساس التربة، حر شديد، عطل حساس الجو.
- سقي يدوي من التطبيق أو سقي تلقائي عند الجفاف، مع وقت تشغيل وفاصل أدنى بين مرات السقي.
- نوع لكل نبتة (عشبية، صبار، عصارية، مزهرة، استوائية، مخصص) يضبط حدود الجفاف والسقي الزائد تلقائياً.
- اسم لكل نبتة يكتب من التطبيق (يدعم العربي).
- معايرة الحساسات (في الهواء = 0 ٪، في الماء = 100 ٪) من التطبيق أو من المنفذ التسلسلي.
- الحساسات لا تُغذّى إلا أثناء القراءة (أقل تآكل وأقل استهلاك).
- جميع الإعدادات تُحفظ في ذاكرة الجهاز وتبقى بعد انقطاع الكهرباء.

## القطع المطلوبة

| القطعة | العدد | ملاحظات |
|---|---|---|
| ESP32-C3 SuperMini | 1 | |
| حساس رطوبة تربة سعوي (Capacitive Soil Moisture v1.2 / v2.0) | 5 | |
| حساس DHT11 | 1 | حرارة ورطوبة الجو |
| مضخة ماء صغيرة 5V | 0–5 | اختياري |
| ترانزستور NPN (S8050 أو 2N2222) | 1 لكل مضخة | |
| مقاومة 470 أوم | 1 لكل مضخة | للقاعدة (Base) |
| دايود 1N4007 أو 1N5819 | 1 لكل مضخة | بالعكس على طرفي المضخة |
| مكثف 470µF / 10V | 1 | على خط 5V |
| رؤوس دبابيس 2.54 مم، أسلاك، شاحن USB-C 5V | — | |

اللوحة مطبوعة ثلاثياً مع شريط نحاس — ملف التصميم في `pcb/` ودليل التركيب المصوّر في `docs/assembly_guide_ar.html`.

## التوصيل (خريطة المنافذ GPIO)

| الوظيفة | نبتة 1 | نبتة 2 | نبتة 3 | نبتة 4 | نبتة 5 |
|---|---|---|---|---|---|
| خرج الحساس AOUT | GPIO4 | GPIO3 | GPIO2 | GPIO1 | GPIO0 |
| المضخة (قاعدة الترانزستور عبر 470 أوم) | GPIO5 | GPIO6 | GPIO7 | GPIO10 | GPIO20 |

| الوظيفة | المنفذ |
|---|---|
| تغذية VCC لكل الحساسات (تشتغل وقت القراءة فقط) | GPIO21 |
| DHT11 DATA | GPIO9 (VCC على 3V3) |
| موجب المضخات + كاثود الدايودات + المكثف | 5V |
| أرضي الحساسات والترانزستورات (Emitter) | GND |

- المضخات تعمل على 5V، ومضخة واحدة فقط تعمل في نفس الوقت.
- ترتيب دبابيس الحساس على اللوحة: يسار AOUT، وسط VCC، يمين GND (ونفس الترتيب للـ DHT11: DATA، VCC، GND).

## البناء (Build) باستخدام TuyaOpen على ويندوز

1. ثبّت [TuyaOpen](https://github.com/tuya/TuyaOpen) واتبع خطوات التهيئة الخاصة به.
2. **مشكلة طول المسارات في ويندوز:** أدوات ESP-IDF تفشل مع المسارات الطويلة، لذلك اربط مجلد TuyaOpen بحرف قرص قصير:
   ```powershell
   subst T: C:\Users\<USER>\TuyaOpen
   cd T:\
   .\export.ps1
   ```
3. انسخ هذا المستودع، ثم أنشئ ملف الترخيص الخاص بك (اختياري — انظر قسم الترخيص):
   ```powershell
   copy src\tuya_config_secrets.h.example src\tuya_config_secrets.h
   ```
   الملف `tuya_config_secrets.h` مستثنى من git ولا يُرفع أبداً.
4. ابنِ المشروع من داخل مجلده:
   ```powershell
   cd <path>\PlantMonitor
   tos.py build        # أو: python $env:OPEN_SDK_ROOT\tos.py build
   ```
   الناتج في `dist/PlantMonitor_<version>/` والملف الكامل للتفليش هو `PlantMonitor_QIO_<version>.bin`.

## التفليش (Flash)

وصّل اللوحة بالـ USB ثم:
```powershell
tos.py flash          # يختار المنفذ ويفلّش
tos.py monitor        # لعرض السجل (Log) والأوامر
```
أو باستخدام esptool مباشرة (الصورة الكاملة على العنوان 0x0):
```powershell
esptool --chip esp32c3 --port COMx --baud 460800 write_flash 0x0 PlantMonitor_QIO_1.0.0.bin
```

## الحصول على ترخيص Tuya و PID

1. سجّل في [platform.tuya.com](https://platform.tuya.com).
2. **PID (معرّف المنتج):** أنشئ منتجاً (Create → Custom solution → Wi-Fi + BLE) وأضف نقاط البيانات (DPs) حسب الجدول أدناه، ثم ضع الـ PID في `TUYA_PRODUCT_ID` داخل `src/tuya_config.h`.
3. **الترخيص (UUID + AuthKey):** من [Purchase → TuyaOpen license](https://platform.tuya.com/purchase/index?type=6) اطلب ترخيصاً (يوجد ترخيصان مجانيان للتجربة)، وتجده في *License Pickup List*.
4. طريقتان لوضع الترخيص في الجهاز:
   - **من المنفذ التسلسلي (مُفضّل، بدون إعادة بناء):** افتح `tos.py monitor` واكتب:
     ```
     auth <UUID> <AUTHKEY>
     ```
     ثم أعد تشغيل اللوحة. الترخيص يُحفظ في ذاكرة الجهاز ويأخذ الأولوية على أي ترخيص مضمّن.
   - **داخل البرنامج:** ضعه في `src/tuya_config_secrets.h` قبل البناء. ⚠️ عندها يصبح الترخيص داخل ملف `.bin` — لا تنشر هذا الملف أبداً.
5. اضغط زر الإعادة 3 مرات لوضع الاقتران، ثم أضف الجهاز من تطبيق Smart Life (البلوتوث يجب أن يكون مفعّلاً).

## أوامر المنفذ التسلسلي

| الأمر | الوظيفة |
|---|---|
| `plant` | عرض القراءات الخام والنسب لكل الحساسات |
| `cal dry [1-5]` | الحساس في الهواء ← يحفظ كـ 0 ٪ |
| `cal wet [1-5]` | الحساس في الماء ← يحفظ كـ 100 ٪ |
| `water <1-5>` | تشغيل مضخة نبتة مرة واحدة (يجب تفعيل المضخات من التطبيق) |
| `auth <uuid> <authkey>` | كتابة ترخيص Tuya في الجهاز |
| `reset` | فك الارتباط من التطبيق |

## نقاط البيانات (44 DP)

</div>

| DP | Code / Name | Type | Mode | Range / Values | Default |
|---|---|---|---|---|---|
| 101 | Moisture plant 1 — رطوبة نبتة 1 | value (%) | report | 0–100 | — |
| 102 | Moisture plant 2 — رطوبة نبتة 2 | value (%) | report | 0–100 | — |
| 103 | Moisture plant 3 — رطوبة نبتة 3 | value (%) | report | 0–100 | — |
| 104 | Moisture plant 4 — رطوبة نبتة 4 | value (%) | report | 0–100 | — |
| 105 | Moisture plant 5 — رطوبة نبتة 5 | value (%) | report | 0–100 | — |
| 106 | Alarm — التنبيهات | bitmap | report | bit0–4 dry, bit5–9 overwater, bit10 soil sensor fault, bit11 too hot, bit12 air sensor fault | — |
| 107 | Pumps installed — المضخات مركّبة | bool | send/report | — | false |
| 108 | Auto water — سقي تلقائي | bool | send/report | — | false |
| 111 | Water now plant 1 — اسقِ نبتة 1 | bool | send/report | — | false |
| 112 | Water now plant 2 — اسقِ نبتة 2 | bool | send/report | — | false |
| 113 | Water now plant 3 — اسقِ نبتة 3 | bool | send/report | — | false |
| 114 | Water now plant 4 — اسقِ نبتة 4 | bool | send/report | — | false |
| 115 | Water now plant 5 — اسقِ نبتة 5 | bool | send/report | — | false |
| 121 | Dry level plant 1 — حد الجفاف 1 | value (%) | send/report | 0–100 | 35 |
| 122 | Dry level plant 2 — حد الجفاف 2 | value (%) | send/report | 0–100 | 8 |
| 123 | Dry level plant 3 — حد الجفاف 3 | value (%) | send/report | 0–100 | 8 |
| 124 | Dry level plant 4 — حد الجفاف 4 | value (%) | send/report | 0–100 | 8 |
| 125 | Dry level plant 5 — حد الجفاف 5 | value (%) | send/report | 0–100 | 8 |
| 131 | Overwater level plant 1 — حد السقي الزائد 1 | value (%) | send/report | 0–100 | 90 |
| 132 | Overwater level plant 2 — حد السقي الزائد 2 | value (%) | send/report | 0–100 | 60 |
| 133 | Overwater level plant 3 — حد السقي الزائد 3 | value (%) | send/report | 0–100 | 60 |
| 134 | Overwater level plant 4 — حد السقي الزائد 4 | value (%) | send/report | 0–100 | 60 |
| 135 | Overwater level plant 5 — حد السقي الزائد 5 | value (%) | send/report | 0–100 | 60 |
| 141 | Pump time plant 1 — مدة السقي 1 | value (s) | send/report | 1–60 | 5 |
| 142 | Pump time plant 2 — مدة السقي 2 | value (s) | send/report | 1–60 | 3 |
| 143 | Pump time plant 3 — مدة السقي 3 | value (s) | send/report | 1–60 | 3 |
| 144 | Pump time plant 4 — مدة السقي 4 | value (s) | send/report | 1–60 | 3 |
| 145 | Pump time plant 5 — مدة السقي 5 | value (s) | send/report | 1–60 | 3 |
| 146 | Min. gap between waterings — أقل فاصل بين السقي | value (min) | send/report | 10–1440 | 360 |
| 147 | Reading interval — فترة القراءة | value (min) | send/report | 1–60 | 1 |
| 148 | Calibrate — معايرة | enum | send/report | none, dry_all, wet_all, reset | none |
| 149 | Air temperature — حرارة الجو | value (°C) | report | DHT11 | — |
| 150 | Air humidity — رطوبة الجو | value (%) | report | DHT11 | — |
| 151 | Heat alert — حد تنبيه الحر | value (°C) | send/report | 25–55 | 38 |
| 161 | Plant type 1 — نوع نبتة 1 | enum | send/report | herb, cactus, succulent, flowering, tropical, custom | herb |
| 162 | Plant type 2 — نوع نبتة 2 | enum | send/report | (same) | succulent |
| 163 | Plant type 3 — نوع نبتة 3 | enum | send/report | (same) | cactus |
| 164 | Plant type 4 — نوع نبتة 4 | enum | send/report | (same) | cactus |
| 165 | Plant type 5 — نوع نبتة 5 | enum | send/report | (same) | cactus |
| 171 | Plant name 1 — اسم نبتة 1 | string | send/report | ≤ 64 bytes UTF-8 | نعناع |
| 172 | Plant name 2 — اسم نبتة 2 | string | send/report | ≤ 64 bytes UTF-8 | هاورثيا |
| 173 | Plant name 3 — اسم نبتة 3 | string | send/report | ≤ 64 bytes UTF-8 | صبار 1 |
| 174 | Plant name 4 — اسم نبتة 4 | string | send/report | ≤ 64 bytes UTF-8 | صبار 2 |
| 175 | Plant name 5 — اسم نبتة 5 | string | send/report | ≤ 64 bytes UTF-8 | صبار 3 |

<div dir="rtl">

اختيار نوع النبتة (161–165) يضبط حدود الجفاف/السقي الزائد تلقائياً: عشبية 35/85، صبار 8/55، عصارية 12/60، مزهرة 30/80، استوائية 40/85، مخصص = بدون تغيير.

</div>

---

## English

**Plant Monitor** watches the soil moisture of **5 plants** plus air temperature/humidity, optionally waters each plant with its own small pump, and is controlled from the **Smart Life / Tuya** app. It runs on an **ESP32-C3 SuperMini** with the **TuyaOpen** C SDK.

- Website page: `LINK_WEBSITE_PAGE` *(to be added)*
- YouTube video: `LINK_YOUTUBE_VIDEO` *(to be added)*

### Features
- 5 capacitive soil sensors (0–100 %), DHT11 air temperature/humidity.
- Alerts: dry soil, overwatering, soil-sensor fault, too hot, air-sensor fault (DP 106 bitmap).
- Manual watering from the app, or automatic watering when dry, with pump run time and a minimum gap between waterings.
- Per-plant type (herb, cactus, succulent, flowering, tropical, custom) presets the alert levels; per-plant name (UTF-8, Arabic OK).
- Calibration (in air = 0 %, in water = 100 %) from the app or the serial console.
- Sensors are powered only while reading (GPIO21). All settings are stored in flash.

### Hardware
ESP32-C3 SuperMini, 5 × capacitive soil moisture sensor (v1.2/v2.0), DHT11, and optionally per pump: 5 V mini pump, NPN transistor (S8050/2N2222), 470 Ω base resistor, 1N4007/1N5819 flyback diode; one 470 µF/10 V capacitor on 5 V. The 3D-printed copper-tape PCB is in `pcb/`; an illustrated Arabic assembly guide is in `docs/assembly_guide_ar.html`.

### Wiring
| Function | Plant 1 | Plant 2 | Plant 3 | Plant 4 | Plant 5 |
|---|---|---|---|---|---|
| Sensor AOUT | GPIO4 | GPIO3 | GPIO2 | GPIO1 | GPIO0 |
| Pump driver (NPN base via 470 Ω) | GPIO5 | GPIO6 | GPIO7 | GPIO10 | GPIO20 |

Sensor VCC (all sensors, switched) → **GPIO21** · DHT11 DATA → **GPIO9** (VCC 3V3) · Pumps + diodes + capacitor → 5V · Only one pump runs at a time.

### Build (Windows, TuyaOpen)
```powershell
subst T: C:\Users\<USER>\TuyaOpen     # short drive letter: ESP-IDF fails on long paths
cd T:\ ; .\export.ps1
cd <path>\PlantMonitor
copy src\tuya_config_secrets.h.example src\tuya_config_secrets.h   # optional, see License
tos.py build
```
Output: `dist/PlantMonitor_<version>/PlantMonitor_QIO_<version>.bin` (full merged image).

### Flash
```powershell
tos.py flash ; tos.py monitor
# or
esptool --chip esp32c3 --port COMx --baud 460800 write_flash 0x0 PlantMonitor_QIO_1.0.0.bin
```

### Tuya license and PID
1. On [platform.tuya.com](https://platform.tuya.com) create a Wi-Fi + BLE product, add the 44 DPs from the table above, and put its PID in `TUYA_PRODUCT_ID` (`src/tuya_config.h`).
2. Get a TuyaOpen license (UUID + AuthKey) from [Purchase → TuyaOpen license](https://platform.tuya.com/purchase/index?type=6) → *License Pickup List*.
3. Write it to the device over serial — `auth <UUID> <AUTHKEY>` in `tos.py monitor`, then reboot. It is stored in flash (KV) and takes priority over any compiled-in value. Alternatively compile it in via `src/tuya_config_secrets.h` (git-ignored) — **then never publish that .bin**, it contains your license.
4. Press reset 3 times to enter pairing mode and add the device in Smart Life.

### Serial commands
`plant` (readings) · `cal dry|wet [1-5]` · `water <1-5>` · `auth <uuid> <authkey>` · `reset` (unbind).

### Project layout
```
src/      application (plant.c = sensors/pumps/DPs, tuya_main.c = Tuya client, cli_cmd.c = serial commands)
pcb/      OpenSCAD sources + STL of the 3D-printed copper-tape PCB
docs/     Arabic assembly guide and images
CMakeLists.txt, app_default.config   TuyaOpen app configuration (board: ESP32-C3)
```
