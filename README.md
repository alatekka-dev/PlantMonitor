<div dir="rtl">

# مراقب النباتات الذكي — Plant Monitor

**اعرف متى تعطش نبتتك — 5 نباتات في تطبيق Smart Life**
ومع المضخات الاختيارية يسقيها بنفسه.

ESP32-C3 SuperMini على لوحة تطبعها بنفسك (ABS + شريط نحاس)، والتحكم من تطبيق Smart Life.

**الحقوق:** © 2026 على تكّة ([alatekka.com](https://alatekka.com)) — الكود بترخيص MIT، وتصميم اللوحة والوثائق بترخيص CC BY-NC-SA 4.0.

- صفحة المشروع: [alatekka.com/project/plant-monitor](https://alatekka.com/project/plant-monitor)
- فيديو الشرح على يوتيوب: https://youtu.be/I9Vq00UjXoM

<img src="docs/assembly_3d.png" alt="مراقب النباتات الذكي: اللوحة المجمّعة مع ESP32-C3 SuperMini" width="720">

## المميزات

1. 🌱 **رطوبة التربة لـ 5 نباتات** — حساس سعوي لكل نبتة يعطي نسبة من 0 إلى 100٪، ولا يشتغل إلا وقت القراءة حتى يعيش أطول.
2. 🪴 **اسم ونوع لكل نبتة** — اكتب الاسم بالعربي، واختر النوع (عشبية، صبار، عصارية، مزهرة، استوائية، مخصص) فتنضبط حدود الجفاف والسقي الزائد تلقائياً.
3. 🔔 **حالة واضحة وتنبيهات** — تحتاج سقي، ممتازة، رطوبة زائدة، غير متاح؛ وتنبيه عند الجفاف أو السقي الزائد أو عطل حساس.
4. 🌡️ **حرارة الجو ورطوبته** — بحساس DHT11، مع تنبيه الحر الشديد.
5. 💧 **سقي يدوي أو تلقائي (اختياري)** — حتى 5 مضخات صغيرة 3–5 فولت: مدة السقي من 1 إلى 60 ثانية، وفاصل أدنى بين المرات، ومضخة واحدة في كل مرة.
6. 🎯 **معايرة لكل حساس** — في الهواء = 0٪ وفي الماء = 100٪ من التطبيق، وكل الإعدادات تبقى بعد انقطاع الكهرباء.

> المعايرة من التطبيق تشمل الحساسات الخمسة معاً؛ ولمعايرة حساس واحد استخدم المنفذ التسلسلي: `cal dry N` في الهواء ثم `cal wet N` في الماء (N من 1 إلى 5).

## ماذا تحتاج؟ (حدود المشروع بصراحة)

1. المضخات **اختيارية**؛ بدونها الجهاز يراقب وينبّه فقط.
2. يحتاج **حساب مطوّر في Tuya** ([platform.tuya.com](https://platform.tuya.com)) و**ترخيص TuyaOpen لكل جهاز** (UUID + AuthKey). Tuya تعطي حالياً ترخيصين مجانيين للتجربة (حسب Tuya).
3. **واي فاي 2.4 GHz فقط**، والبلوتوث مفعّل في الجوال وقت الإضافة؛ التطبيق يحتاج إنترنت.
4. **المعايرة لازمة لكل حساس** قبل الاعتماد على النسبة؛ النسبة تقريبية وتختلف حسب التربة.
5. مشروع «اصنعه بنفسك»: طباعة ولحام وتجميع — ليس منتجاً جاهزاً للبيع. DHT11 دقته تقريبية.

## البدء السريع: البرنامج الجاهز

لا تحتاج بناء الكود. البرنامج المنشور في [Releases](https://github.com/alatekka-dev/PlantMonitor/releases/latest) باسم `plant-monitor-esp32c3.bin` **لا يحتوي أي ترخيص**؛ كل مستخدم يضع ترخيص TuyaOpen الخاص به. البرنامج الجاهز يستخدم منتج Tuya الخاص بعلى تكّة (PID `ztdor6lg1yiwvkbs`)، لذلك تحتاج ترخيصك فقط؛ إنشاء PID خاص بك مطلوب فقط إذا بنيت نسخة معدّلة.

### أسهل طريقة (موصى بها): من صفحة المشروع

افتح [alatekka.com/project/plant-monitor](https://alatekka.com/project/plant-monitor) من متصفح Chrome أو Edge على الكمبيوتر، ووصّل ESP32-C3 SuperMini بكابل USB، ثم:

1. اضغط زر التثبيت لرفع البرنامج إلى اللوحة مباشرة من المتصفح.
2. اكتب UUID و AuthKey في النموذج؛ يُرسَل الترخيص إلى اللوحة عبر المنفذ التسلسلي، ويبقى داخل متصفحك ولا يُرفع لأي خادم.
3. أضف الجهاز من تطبيق Smart Life (واي فاي 2.4 GHz، والبلوتوث مفعّل في الجوال).
4. نفّذ المعايرة من التطبيق (الحساسات الخمسة معاً: في الهواء ثم في الماء)، أو لحساس واحد عبر المنفذ التسلسلي `cal dry N` / `cal wet N`.

### الطريقة اليدوية (بديل)

1. نزّل `plant-monitor-esp32c3.bin` من [Releases](https://github.com/alatekka-dev/PlantMonitor/releases/latest) وارفعه على العنوان 0x0:
   ```powershell
   esptool --chip esp32c3 --port COMx --baud 460800 write_flash 0x0 plant-monitor-esp32c3.bin
   ```
2. افتح المنفذ التسلسلي (مثلاً `tos.py monitor` أو أي برنامج Serial Monitor) واكتب ترخيصك، ثم أعد تشغيل اللوحة:
   ```
   auth <UUID> <AUTHKEY>
   ```
3. اضغط زر RST ثلاث مرات بسرعة، وأضف الجهاز من تطبيق Smart Life.
4. نفّذ المعايرة من التطبيق (الحساسات الخمسة معاً) أو لحساس واحد بـ `cal dry N` / `cal wet N`.

### حل المشاكل

| المشكلة | الحل |
|---|---|
| المنفذ لا يظهر في المتصفح أو الكمبيوتر | استخدم كابل USB يدعم البيانات (بعض الكابلات للشحن فقط)، أو اضغط زر BOOT مع التوصيل واستمر بالضغط حتى يبدأ الرفع |
| إضافة الجهاز في التطبيق تفشل | تأكد أن الواي فاي 2.4 GHz وأن البلوتوث مفعّل في الجوال، ثم اضغط زر RST ثلاث مرات بسرعة وحاول مجدداً |
| القراءة ثابتة على 0٪ أو 100٪ | عاير ذلك الحساس عبر المنفذ التسلسلي (`cal dry N` ثم `cal wet N`)، وتأكد من توصيله (AOUT و VCC و GND) |

## القطع المطلوبة

| القطعة | العدد | ملاحظات |
|---|---|---|
| ESP32-C3 SuperMini | 1 | |
| حساس رطوبة التربة السعوي (v1.2) | 5 | واحد لكل نبتة |
| حساس DHT11 | 1 | حرارة الجو ورطوبته |
| مضخة صغيرة 3–5 فولت | 0–5 | اختيارية؛ تعمل على 5 فولت من USB |
| ترانزستور NPN (S8050 أو 2N2222) | 1 لكل مضخة | |
| مقاومة 470 أوم | 1 لكل مضخة | على قاعدة الترانزستور (Base) |
| دايود 1N4007 أو 1N5819 | 1 لكل مضخة | معكوس على طرفي المضخة |
| مكثف 470µF / 10V | 1 | على خط 5V |
| أطراف (Pin header) 2.54 مم، أسلاك، شاحن USB-C 5V | — | |

اللوحة مطبوعة بالطابعة ثلاثية الأبعاد (ABS) مع شريط نحاس — ملفات التصميم في `pcb/` ودليل الطباعة والتركيب المصوّر في `docs/assembly_guide_ar.html`.

### اللوحة المطبوعة v2 (الأحدث)

<img src="docs/v2/assembly_1_top_3d.png" alt="اللوحة v2 مركّبة من الوجه العلوي" width="360"> <img src="docs/v2/assembly_2_bottom_3d.png" alt="اللوحة v2 من الوجه السفلي: النحاس واللحام" width="420">

- القطع والكتابة المحفورة ومجاري الأسلاك على الوجه العلوي، والمسارات البارزة (للنحاس واللحام) على الوجه السفلي.
- كل مجرى سلك له ثقب في بدايته ونهايته: السلك ينزل للوجه السفلي ويُلحم مع رجل القطعة.
- سماكة 2.0 مم حتى تطلع رجل الهيدر القصيرة تحت النحاس للحام، وحلقات بيضاوية عريضة حول الثقوب حتى لا تضيع عند التقطيع.
- ملف طباعة جاهز لـ Creality K1C (فوهة 0.4، ABS): `pcb/v2/PlantMonitor_PCB_v2_K1C_ABS.3mf`، وملف `STL` وملفات OpenSCAD وشرح الطباعة والتركيب في `pcb/v2/اقرأني.txt`. صور التركيب من الوجهين في `docs/v2/`.
- النسخة الأولى (v1) باقية في `pcb/` للمرجع.

## التوصيل (GPIO)

| الوظيفة | نبتة 1 | نبتة 2 | نبتة 3 | نبتة 4 | نبتة 5 |
|---|---|---|---|---|---|
| خرج الحساس AOUT | GPIO4 | GPIO3 | GPIO2 | GPIO1 | GPIO0 |
| المضخة (قاعدة الترانزستور عبر 470 أوم) | GPIO5 | GPIO6 | GPIO7 | GPIO10 | GPIO20 |

| الوظيفة | المنفذ |
|---|---|
| تغذية VCC لكل الحساسات (تشتغل وقت القراءة فقط) | GPIO21 |
| DHT11 DATA | GPIO9 (VCC على 3V3) |
| موجب المضخات + كاثود الدايودات + موجب المكثف | 5V |
| أرضي الحساسات و DHT11 و Emitter الترانزستورات | GND |

- مضخة واحدة فقط تعمل في كل مرة.
- ترتيب أطراف الحساس على اللوحة: يسار AOUT، وسط VCC، يمين GND (ونفس الترتيب لـ DHT11: DATA، VCC، GND).

## البناء (Build) باستخدام TuyaOpen على ويندوز

1. ثبّت [TuyaOpen](https://github.com/tuya/TuyaOpen) واتبع خطوات التهيئة الخاصة به.
2. **مشكلة طول المسارات في ويندوز:** أدوات ESP-IDF تفشل مع المسارات الطويلة، لذلك اربط مجلد TuyaOpen بحرف قرص قصير:
   ```powershell
   subst T: C:\Users\<USER>\TuyaOpen
   cd T:\
   .\export.ps1
   ```
3. انسخ هذا المستودع. (اختياري) لتضمين الترخيص داخل البرنامج:
   ```powershell
   copy src\tuya_config_secrets.h.example src\tuya_config_secrets.h
   ```
   الملف `tuya_config_secrets.h` مستثنى من git ولا يُرفع أبداً.
4. ابنِ المشروع من داخل مجلده:
   ```powershell
   cd <path>\PlantMonitor
   python $env:OPEN_SDK_ROOT\tos.py build
   ```
   الناتج في `dist/PlantMonitor_<version>/`، والملف الكامل هو `PlantMonitor_QIO_<version>.bin`.

## رفع البرنامج (Flash)

وصّل اللوحة بالـ USB ثم:
```powershell
python $env:OPEN_SDK_ROOT\tos.py flash
python $env:OPEN_SDK_ROOT\tos.py monitor
```
أو باستخدام esptool مباشرة (الصورة الكاملة على العنوان 0x0):
```powershell
esptool --chip esp32c3 --port COMx --baud 460800 write_flash 0x0 PlantMonitor_QIO_1.0.0.bin
```

## ترخيص TuyaOpen و PID

1. سجّل حساب مطوّر في [platform.tuya.com](https://platform.tuya.com).
2. **PID (معرّف المنتج) — للنسخة المعدّلة فقط:** البرنامج الجاهز يستخدم PID على تكّة `ztdor6lg1yiwvkbs`. إذا بنيت نسخة خاصة بك، أنشئ منتجاً (Wi-Fi + BLE) وأضف نقاط البيانات (DP) حسب الجدول أدناه، ثم ضع الـ PID في `TUYA_PRODUCT_ID` داخل `src/tuya_config.h`.
3. **ترخيص TuyaOpen (UUID + AuthKey):** من [Purchase → TuyaOpen](https://platform.tuya.com/purchase/index?type=6)، وتجده بعدها في *License Pickup List*. كل جهاز يحتاج ترخيصاً خاصاً به.
4. طريقتان لوضع الترخيص في الجهاز:
   - **من المنفذ التسلسلي (مُفضّلة، بدون إعادة بناء):** افتح `tos.py monitor` واكتب:
     ```
     auth <UUID> <AUTHKEY>
     ```
     ثم أعد تشغيل اللوحة. الترخيص يُحفظ في ذاكرة الجهاز ويأخذ الأولوية على أي ترخيص داخل البرنامج.
   - **داخل البرنامج:** ضعه في `src/tuya_config_secrets.h` قبل البناء. **تنبيه:** عندها يصبح الترخيص داخل ملف `.bin`، فلا تنشر هذا الملف أبداً.
5. اضغط زر RST ثلاث مرات بسرعة لوضع الإضافة، ثم أضف الجهاز من تطبيق Smart Life (واي فاي 2.4 GHz، والبلوتوث مفعّل).
6. نفّذ المعايرة قبل الاعتماد على النسبة: من التطبيق للحساسات الخمسة معاً، أو لحساس واحد بـ `cal dry N` / `cal wet N`.

## أوامر المنفذ التسلسلي

| الأمر | الوظيفة |
|---|---|
| `plant` | عرض القراءات الخام والنسب لكل الحساسات |
| `cal dry [1-5]` | الحساس في الهواء ← يُحفظ كـ 0٪ |
| `cal wet [1-5]` | الحساس في الماء ← يُحفظ كـ 100٪ |
| `water <1-5>` | تشغيل مضخة نبتة مرة واحدة (فعّل المضخات من التطبيق أولاً) |
| `auth <uuid> <authkey>` | كتابة ترخيص TuyaOpen في الجهاز |
| `reset` | فك ارتباط الجهاز من التطبيق |

## نقاط البيانات (44 DP)

</div>

| DP | Name — الاسم | Type | Mode | Range / Values | Default |
|---|---|---|---|---|---|
| 101 | Moisture plant 1 — رطوبة التربة نبتة 1 | value (%) | report | 0–100 | — |
| 102 | Moisture plant 2 — رطوبة التربة نبتة 2 | value (%) | report | 0–100 | — |
| 103 | Moisture plant 3 — رطوبة التربة نبتة 3 | value (%) | report | 0–100 | — |
| 104 | Moisture plant 4 — رطوبة التربة نبتة 4 | value (%) | report | 0–100 | — |
| 105 | Moisture plant 5 — رطوبة التربة نبتة 5 | value (%) | report | 0–100 | — |
| 106 | Alarm — التنبيهات | bitmap | report | bit0–4 dry, bit5–9 over-watered, bit10 soil sensor fault, bit11 too hot, bit12 air sensor fault | — |
| 107 | Pumps installed — المضخات مركّبة | bool | send/report | — | false |
| 108 | Auto watering — سقي تلقائي | bool | send/report | — | false |
| 111 | Water now plant 1 — سقي يدوي نبتة 1 | bool | send/report | — | false |
| 112 | Water now plant 2 — سقي يدوي نبتة 2 | bool | send/report | — | false |
| 113 | Water now plant 3 — سقي يدوي نبتة 3 | bool | send/report | — | false |
| 114 | Water now plant 4 — سقي يدوي نبتة 4 | bool | send/report | — | false |
| 115 | Water now plant 5 — سقي يدوي نبتة 5 | bool | send/report | — | false |
| 121 | Dry level plant 1 — حد الجفاف نبتة 1 | value (%) | send/report | 0–100 | 35 |
| 122 | Dry level plant 2 — حد الجفاف نبتة 2 | value (%) | send/report | 0–100 | 8 |
| 123 | Dry level plant 3 — حد الجفاف نبتة 3 | value (%) | send/report | 0–100 | 8 |
| 124 | Dry level plant 4 — حد الجفاف نبتة 4 | value (%) | send/report | 0–100 | 8 |
| 125 | Dry level plant 5 — حد الجفاف نبتة 5 | value (%) | send/report | 0–100 | 8 |
| 131 | Over-watered level plant 1 — حد السقي الزائد نبتة 1 | value (%) | send/report | 0–100 | 90 |
| 132 | Over-watered level plant 2 — حد السقي الزائد نبتة 2 | value (%) | send/report | 0–100 | 60 |
| 133 | Over-watered level plant 3 — حد السقي الزائد نبتة 3 | value (%) | send/report | 0–100 | 60 |
| 134 | Over-watered level plant 4 — حد السقي الزائد نبتة 4 | value (%) | send/report | 0–100 | 60 |
| 135 | Over-watered level plant 5 — حد السقي الزائد نبتة 5 | value (%) | send/report | 0–100 | 60 |
| 141 | Pump time plant 1 — مدة السقي نبتة 1 | value (s) | send/report | 1–60 | 5 |
| 142 | Pump time plant 2 — مدة السقي نبتة 2 | value (s) | send/report | 1–60 | 3 |
| 143 | Pump time plant 3 — مدة السقي نبتة 3 | value (s) | send/report | 1–60 | 3 |
| 144 | Pump time plant 4 — مدة السقي نبتة 4 | value (s) | send/report | 1–60 | 3 |
| 145 | Pump time plant 5 — مدة السقي نبتة 5 | value (s) | send/report | 1–60 | 3 |
| 146 | Min. gap between waterings — الفاصل الأدنى بين مرات السقي | value (min) | send/report | 10–1440 | 360 |
| 147 | Reading interval — فترة القراءة | value (min) | send/report | 1–60 | 1 |
| 148 | Calibrate — المعايرة | enum | send/report | none, dry_all, wet_all, reset | none |
| 149 | Air temperature — حرارة الجو | value (°C) | report | DHT11 | — |
| 150 | Air humidity — رطوبة الجو | value (%) | report | DHT11 | — |
| 151 | Heat alert — حد تنبيه الحر الشديد | value (°C) | send/report | 25–55 | 38 |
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

أنواع النباتات (161–165): herb = عشبية، cactus = صبار، succulent = عصارية، flowering = مزهرة، tropical = استوائية، custom = مخصص. اختيار النوع يضبط حد الجفاف / حد السقي الزائد تلقائياً: عشبية 35/85، صبار 8/55، عصارية 12/60، مزهرة 30/80، استوائية 40/85، مخصص بدون تغيير.

## الحقوق والترخيص

- البرنامج والكود (`src/` وملفات البناء): ترخيص MIT — انظر [LICENSE](LICENSE).
- تصميم اللوحة والوثائق (`pcb/` و `docs/`): CC BY-NC-SA 4.0 (استخدام غير تجاري مع ذكر المصدر) — انظر [LICENSE-hardware.md](LICENSE-hardware.md).
- Tuya و Smart Life و TuyaOpen علامات تجارية لأصحابها.

© 2026 على تكّة · [alatekka.com](https://alatekka.com)

</div>

---

## English

# Plant Monitor

**Know when your plants are thirsty — 5 plants in the Smart Life app.** With the optional pumps, it waters them itself.

ESP32-C3 SuperMini on a board you print yourself (ABS + copper tape), controlled from the Smart Life app (Tuya, TuyaOpen C SDK).

- Project page: [alatekka.com/project/plant-monitor](https://alatekka.com/project/plant-monitor)
- YouTube video: https://youtu.be/I9Vq00UjXoM

### Features
1. **Soil moisture for 5 plants** — a capacitive sensor per plant, 0–100 %, powered only while reading so it lasts longer.
2. **A name and type per plant** — name it in Arabic, pick a type and the dry / over-watered limits are set for you.
3. **Clear status and alerts** — needs water, great, too wet, offline; alerts for dry soil, over-watering or a sensor fault.
4. **Air temperature and humidity** — DHT11, with a heat alert.
5. **Manual or automatic watering (optional)** — up to 5 small 3–5 V pumps: 1–60 s per run, a minimum gap between runs, one pump at a time.
6. **Per-sensor calibration** — air = 0 %, water = 100 % from the app; all settings survive a power cut.

> Calibration from the app covers all 5 sensors together; to calibrate a single sensor use the serial console: `cal dry N` in air, then `cal wet N` in water (N = 1–5).

### What you need (honest limits)
1. Pumps are optional; without them the device monitors and alerts only.
2. A Tuya developer account and one TuyaOpen license (UUID + AuthKey) per device. Tuya currently gives two free trial licenses (per Tuya).
3. 2.4 GHz Wi-Fi only, Bluetooth on in the phone while adding the device; the app needs internet.
4. Calibrate every sensor before trusting the percentage; it is approximate and depends on the soil.
5. A DIY project (printing, soldering, assembly), not a finished product. The DHT11 is approximate.

### Quick start: ready-made firmware
The release asset `plant-monitor-esp32c3.bin` in [Releases](https://github.com/alatekka-dev/PlantMonitor/releases/latest) contains **no license**; every user enters their own TuyaOpen license. The ready-made firmware uses alatekka's Tuya product (PID `ztdor6lg1yiwvkbs`), so you only need your own license; creating your own PID is only needed for a custom build.

**Easiest (recommended):** open [alatekka.com/project/plant-monitor](https://alatekka.com/project/plant-monitor) in Chrome or Edge on a computer, plug in the board, then (1) install the firmware from the browser, (2) enter your UUID and AuthKey in the form — sent to the board over Web Serial, they stay in your browser, (3) add the device in Smart Life, (4) calibrate in the app (all 5 sensors together) or one sensor over serial with `cal dry N` / `cal wet N`.

**Manual (alternative):** flash `plant-monitor-esp32c3.bin` at 0x0 (`esptool --chip esp32c3 --port COMx --baud 460800 write_flash 0x0 plant-monitor-esp32c3.bin`), type `auth <UUID> <AUTHKEY>` in a serial monitor, reboot, press RST three times quickly, pair in Smart Life, calibrate.

**Troubleshooting**
- Port not found: use a USB *data* cable, or hold BOOT while plugging in.
- Pairing fails: 2.4 GHz Wi-Fi only and Bluetooth on in the phone; press RST three times quickly and retry.
- Reading stuck at 0 % or 100 %: calibrate that sensor over serial (`cal dry N`, then `cal wet N`) or check its wiring (AOUT, VCC, GND).

### Hardware
ESP32-C3 SuperMini, 5 × capacitive soil moisture sensor (v1.2), DHT11; per optional pump: 3–5 V mini pump (runs on 5 V USB), NPN transistor (S8050/2N2222), 470 Ω base resistor, 1N4007/1N5819 diode; one 470 µF/10 V capacitor on 5 V. Board sources in `pcb/`, illustrated Arabic guide in `docs/assembly_guide_ar.html`.

**Printed board v2 (latest):** parts, engraved outlines and wire grooves on top; raised copper-tape traces on the bottom (solder side). Every wire groove has a hole at each end so the wire drops through and is soldered next to the part's leg. 2.0 mm thick so standard header pins reach the solder side; wide oval pads that survive slicing. Ready-to-print Creality K1C 0.4 / ABS project `pcb/v2/PlantMonitor_PCB_v2_K1C_ABS.3mf`, STL and OpenSCAD sources in `pcb/v2/`, assembly renders of both faces in `docs/v2/`. v1 stays in `pcb/` for reference.

### Wiring
| Function | Plant 1 | Plant 2 | Plant 3 | Plant 4 | Plant 5 |
|---|---|---|---|---|---|
| Sensor AOUT | GPIO4 | GPIO3 | GPIO2 | GPIO1 | GPIO0 |
| Pump driver (NPN base via 470 Ω) | GPIO5 | GPIO6 | GPIO7 | GPIO10 | GPIO20 |

Sensor VCC (all sensors, switched) → **GPIO21** · DHT11 DATA → **GPIO9** (VCC 3V3) · pumps + diode cathodes + capacitor → 5V · one pump at a time.

### Build (Windows, TuyaOpen)
```powershell
subst T: C:\Users\<USER>\TuyaOpen     # short drive letter: ESP-IDF fails on long paths
cd T:\ ; .\export.ps1
cd <path>\PlantMonitor
copy src\tuya_config_secrets.h.example src\tuya_config_secrets.h   # optional, see license
python $env:OPEN_SDK_ROOT\tos.py build
```
Output: `dist/PlantMonitor_<version>/PlantMonitor_QIO_<version>.bin` (full merged image, flash at 0x0).

### Flash
```powershell
python $env:OPEN_SDK_ROOT\tos.py flash ; python $env:OPEN_SDK_ROOT\tos.py monitor
# or
esptool --chip esp32c3 --port COMx --baud 460800 write_flash 0x0 PlantMonitor_QIO_1.0.0.bin
```

### TuyaOpen license and PID
1. PID — custom builds only (the ready-made firmware uses alatekka's PID `ztdor6lg1yiwvkbs`): on [platform.tuya.com](https://platform.tuya.com) create a Wi-Fi + BLE product, add the 44 DPs from the table above and put its PID in `TUYA_PRODUCT_ID` (`src/tuya_config.h`).
2. Get a TuyaOpen license (UUID + AuthKey) from [Purchase → TuyaOpen](https://platform.tuya.com/purchase/index?type=6) → *License Pickup List*.
3. Write it over serial: `auth <UUID> <AUTHKEY>` in the monitor, then reboot. It is stored in flash and takes priority over a compiled-in value. Or compile it in via the git-ignored `src/tuya_config_secrets.h` — **then never publish that .bin**, it contains your license.
4. Press RST three times quickly to enter pairing mode and add the device in Smart Life (2.4 GHz Wi-Fi, Bluetooth on).
5. Calibrate: from the app for all 5 sensors together, or one sensor with `cal dry N` / `cal wet N`.

### Serial commands
`plant` (readings) · `cal dry|wet [1-5]` · `water <1-5>` · `auth <uuid> <authkey>` · `reset` (unbind).

### Project layout
```
src/      application (plant.c = sensors/pumps/DPs, tuya_main.c = Tuya client, cli_cmd.c = serial commands)
pcb/      OpenSCAD sources + STL of the 3D-printed copper-tape board (v1); pcb/v2/ = v2 + K1C print project
docs/     Arabic print & assembly guide and images; docs/v2/ = v2 assembly renders
CMakeLists.txt, app_default.config   TuyaOpen app configuration (board: ESP32-C3)
```

### License
- Firmware and source code (`src/`, build files): MIT — see [LICENSE](LICENSE).
- Board design and documentation (`pcb/`, `docs/`): CC BY-NC-SA 4.0 — see [LICENSE-hardware.md](LICENSE-hardware.md).
- Tuya, Smart Life and TuyaOpen are trademarks of their owners.

© 2026 alatekka · [alatekka.com](https://alatekka.com)

<div dir="rtl">

**الحقوق:** © 2026 على تكّة ([alatekka.com](https://alatekka.com)) — الكود بترخيص [MIT](LICENSE)، وتصميم اللوحة والوثائق بترخيص [CC BY-NC-SA 4.0](LICENSE-hardware.md).

</div>
