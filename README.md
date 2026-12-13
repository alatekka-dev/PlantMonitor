<div dir="rtl">

# مراقب النباتات الذكي — Plant Monitor

**اعرف متى تعطش نبتتك — 4 نباتات + رذاذ ضباب في تطبيق Smart Life**
ومع المضخات الاختيارية يسقيها بنفسه، ومع وحدة رذاذ الضباب الاختيارية يرطّب الجو حولها.

ESP32-C3 SuperMini على لوحة تطبعها بنفسك (ABS + شريط نحاس)، والتحكم من تطبيق Smart Life.

> **الإصدار 1.3.0 — 4 نباتات + رذاذ ضباب بثلاثة أوضاع تشغيل:** النباتات على المنافذ 1 و 2 و 4 و 5. **المنفذ 3 ليس نبتة**: في كثير من لوحات ESP32-C3 SuperMini توجد مقاومة رفع (pull-up) على GPIO2 لأنه من أطراف الإقلاع (strapping pin)، وحساس التربة السعوي لا يستطيع التغلّب عليها، فتبقى القراءة عند أعلى قيمة دائماً. لذلك لا يُستخدم مدخل حساس المنفذ 3 (GPIO2)، ومخرج مضخته (GPIO7) يشغّل **وحدة رذاذ ضباب صناعي**. الجديد في 1.3.0: تختار «وضع التشغيل» للرذاذ من التطبيق (يدوي، أو حسب رطوبة الجو، أو مؤقّت)، وكل تشغيل يتوقف بنفسه بعد «مدة التشغيل»، والرذاذ التلقائي **لم يعد يحتاج تفعيل «السقي التلقائي»**؛ يكفيه «تفعيل المضخات». **واللوحة المطبوعة الحالية v3** أُزيل منها مقبس حساس التربة 3، وحُفر على المخرج 3 «MIST» (التفاصيل في قسمي «اللوحة المطبوعة» و«رذاذ الضباب» أدناه).

**الحقوق:** © 2026 على تكّة ([alatekka.com](https://alatekka.com)) — الكود بترخيص MIT، وتصميم اللوحة والوثائق بترخيص CC BY-NC-SA 4.0.

- صفحة المشروع: [alatekka.com/project/plant-monitor](https://alatekka.com/project/plant-monitor)
- فيديو الشرح على يوتيوب: https://youtu.be/I9Vq00UjXoM

<img src="docs/assembly_3d.png" alt="مراقب النباتات الذكي: اللوحة المجمّعة مع ESP32-C3 SuperMini" width="720">

## المميزات

1. 🌱 **رطوبة التربة لـ 4 نباتات** — حساس سعوي لكل نبتة يعطي نسبة من 0 إلى 100٪، ولا يشتغل إلا وقت القراءة حتى يعيش أطول. المنفذ الذي لا يوصَّل به حساس يُكتشف تلقائياً ويُستبعد (0٪ بلا تنبيهات ولا سقي).
2. 🪴 **اسم ونوع لكل نبتة** — اكتب الاسم بالعربي، واختر النوع (عشبية، صبار، عصارية، مزهرة، استوائية، مخصص) فتنضبط حدود الجفاف والسقي الزائد تلقائياً.
3. 🔔 **حالة واضحة وتنبيهات** — تحتاج سقي، ممتازة، رطوبة زائدة، غير متاح؛ وتنبيه عند الجفاف أو السقي الزائد أو عطل حساس.
4. 🌡️ **حرارة الجو ورطوبته** — بحساس DHT11 أو DHT22 (يُعرف النوع تلقائياً)، مع تنبيه الحر الشديد.
5. 💧 **سقي يدوي أو تلقائي (اختياري)** — حتى 4 مضخات صغيرة 3–5 فولت: مدة السقي من 1 إلى 60 ثانية، وفاصل أدنى بين المرات، ومضخة واحدة في كل مرة.
6. 🌫️ **رذاذ ضباب صناعي (اختياري)** — وحدة رذاذ 5 فولت على مخرج المنفذ 3، بثلاثة أوضاع تشغيل تختارها من التطبيق: يدوي (بالزر فقط)، أو حسب رطوبة الجو (يبدأ تحت حد تختاره ويتوقف عند حد آخر)، أو مؤقّت (تشغيل كل ساعة أو 2 أو 4 أو 8 ساعات). كل تشغيل يتوقف بنفسه بعد «مدة التشغيل» (1–60 دقيقة)، والتطبيق يعرض الدقائق الباقية.
7. 🎯 **معايرة لكل حساس** — في الهواء = 0٪ وفي الماء = 100٪ من التطبيق. المعايرة والحدود والأسماء والاقتران بالتطبيق تبقى كلها بعد انقطاع الكهرباء.

> المعايرة من التطبيق تشمل كل الحساسات الموصولة معاً (حتى 4)؛ ولمعايرة حساس واحد استخدم المنفذ التسلسلي: `cal dry N` في الهواء ثم `cal wet N` في الماء (N = 1 أو 2 أو 4 أو 5).

## ماذا تحتاج؟ (حدود المشروع بصراحة)

1. المضخات ووحدة رذاذ الضباب **اختيارية**؛ بدونها الجهاز يراقب وينبّه فقط.
2. يحتاج **حساب مطوّر في Tuya** ([platform.tuya.com](https://platform.tuya.com)) و**ترخيص TuyaOpen لكل جهاز** (UUID + AuthKey). Tuya تعطي حالياً ترخيصين مجانيين للتجربة (حسب Tuya).
3. **واي فاي 2.4 GHz فقط**، والبلوتوث مفعّل في الجوال وقت الإضافة؛ التطبيق يحتاج إنترنت.
4. **المعايرة لازمة لكل حساس** قبل الاعتماد على النسبة؛ النسبة تقريبية وتختلف حسب التربة.
5. مشروع «اصنعه بنفسك»: طباعة ولحام وتجميع — ليس منتجاً جاهزاً للبيع. DHT11 دقته تقريبية.
6. **4 نباتات وليس 5:** مدخل حساس المنفذ 3 (GPIO2) غير صالح لحساس التربة على كثير من لوحات ESP32-C3 SuperMini (مقاومة رفع على طرف الإقلاع)، فلا يُستخدم، ومخرجه لرذاذ الضباب. في اللوحة v3 أُزيل مقبس الحساس 3 أصلاً؛ وفي اللوحة v2 يبقى صف الحساس 3 فارغاً.

## البدء السريع: البرنامج الجاهز

لا تحتاج بناء الكود. البرنامج المنشور في [Releases](https://github.com/alatekka-dev/PlantMonitor/releases/latest) باسم `plant-monitor-esp32c3.bin` **لا يحتوي أي ترخيص**؛ كل مستخدم يضع ترخيص TuyaOpen الخاص به. البرنامج الجاهز يستخدم منتج Tuya الخاص بعلى تكّة (PID `ztdor6lg1yiwvkbs`)، لذلك تحتاج ترخيصك فقط؛ إنشاء PID خاص بك مطلوب فقط إذا بنيت نسخة معدّلة.

### أسهل طريقة (موصى بها): من صفحة المشروع

افتح [alatekka.com/project/plant-monitor](https://alatekka.com/project/plant-monitor) من متصفح Chrome أو Edge على الكمبيوتر، ووصّل ESP32-C3 SuperMini بكابل USB، ثم:

1. اضغط زر التثبيت لرفع البرنامج إلى اللوحة مباشرة من المتصفح.
2. اكتب UUID و AuthKey في النموذج؛ يُرسَل الترخيص إلى اللوحة عبر المنفذ التسلسلي، ويبقى داخل متصفحك ولا يُرفع لأي خادم.
3. أضف الجهاز من تطبيق Smart Life (واي فاي 2.4 GHz، والبلوتوث مفعّل في الجوال). الجهاز الجديد غير المقترن يكون في وضع الإضافة بنفسه بعد رفع البرنامج وكتابة الترخيص؛ لا تحتاج ضغط أي زر.
4. نفّذ المعايرة من التطبيق (كل الحساسات الموصولة معاً: في الهواء ثم في الماء)، أو لحساس واحد عبر المنفذ التسلسلي `cal dry N` / `cal wet N`.

### الطريقة اليدوية (بديل)

1. نزّل `plant-monitor-esp32c3.bin` من [Releases](https://github.com/alatekka-dev/PlantMonitor/releases/latest) وارفعه على العنوان 0x0:
   ```powershell
   esptool --chip esp32c3 --port COMx --baud 460800 write_flash 0x0 plant-monitor-esp32c3.bin
   ```
2. افتح المنفذ التسلسلي (مثلاً `tos.py monitor` أو أي برنامج Serial Monitor) واكتب ترخيصك، ثم أعد تشغيل اللوحة:
   ```
   auth <UUID> <AUTHKEY>
   ```
3. أضف الجهاز من تطبيق Smart Life: الجهاز الجديد غير المقترن يكون في وضع الإضافة بنفسه بعد رفع البرنامج وكتابة الترخيص. لإعادة الإضافة لاحقاً احذف الجهاز من تطبيق Smart Life (الحذف يعيده إلى وضع الإضافة).
4. نفّذ المعايرة من التطبيق (كل الحساسات الموصولة معاً) أو لحساس واحد بـ `cal dry N` / `cal wet N`.

### حل المشاكل

| المشكلة | الحل |
|---|---|
| المنفذ لا يظهر في المتصفح أو الكمبيوتر | استخدم كابل USB يدعم البيانات (بعض الكابلات للشحن فقط)، أو اضغط زر BOOT مع التوصيل واستمر بالضغط حتى يبدأ الرفع |
| إضافة الجهاز في التطبيق تفشل | تأكد أن الواي فاي 2.4 GHz وأن البلوتوث مفعّل في الجوال وأن الترخيص كُتب في اللوحة. إذا كان الجهاز مضافاً من قبل فاحذفه من تطبيق Smart Life (الحذف يعيده إلى وضع الإضافة) ثم أضفه من جديد. ضغط زر RST ثلاث مرات لم يعد يدخل وضع الإضافة: أُلغي حتى يبقى الاقتران بعد انقطاع الكهرباء |
| القراءة ثابتة على 0٪ أو 100٪ | عاير ذلك الحساس عبر المنفذ التسلسلي (`cal dry N` ثم `cal wet N`)، وتأكد من توصيله (AOUT و VCC و GND). المنفذ الذي لا يُكتشف فيه حساس يظهر 0٪، والمنفذ 3 ليس نبتة (هو لرذاذ الضباب) |
| الرذاذ لا يشتغل | تأكد من «تفعيل المضخات» في التطبيق (السقي التلقائي غير مطلوب للرذاذ). في وضع «حسب رطوبة الجو» يلزم حساس جو يعمل وحد بدء أكبر من 0، وينتظر 5 دقائق بين كل تشغيل تلقائي والذي بعده. في الوضع المؤقّت بعد انقطاع الكهرباء يأتي أول تشغيل بعد مرور فترة كاملة. والرذاذ يتوقف مؤقتاً أثناء عمل أي مضخة |

## القطع المطلوبة

| القطعة | العدد | ملاحظات |
|---|---|---|
| ESP32-C3 SuperMini | 1 | |
| حساس رطوبة التربة السعوي (v1.2) | 4 | واحد لكل نبتة (المنافذ 1 و 2 و 4 و 5)؛ المنفذ 3 يبقى بلا حساس |
| حساس DHT11 أو DHT22 | 1 | حرارة الجو ورطوبته؛ يُعرف النوع تلقائياً |
| مضخة صغيرة 3–5 فولت | 0–4 | اختيارية؛ تعمل على 5 فولت من USB |
| وحدة رذاذ ضباب 5 فولت (مثل وحدة الرذاذ بالموجات فوق الصوتية) | 0–1 | اختيارية؛ توصل على المخرج 3 (المحفور عليه MIST في اللوحة v3) |
| ترانزستور NPN (S8050 أو 2N2222) | 1 لكل مضخة + 1 للرذاذ | |
| مقاومة 470 أوم | 1 لكل مضخة + 1 للرذاذ | على قاعدة الترانزستور (Base) |
| دايود 1N4007 أو 1N5819 | 1 لكل مضخة + 1 للرذاذ | معكوس على طرفي المضخة (أو وحدة الرذاذ) |
| مكثف 470µF / 10V | 1 | على خط 5V |
| أطراف (Pin header) 2.54 مم، أسلاك، شاحن USB-C 5V | — | |

اللوحة مطبوعة بالطابعة ثلاثية الأبعاد (ABS) مع شريط نحاس — ملفات التصميم في `pcb/` (اللوحة الحالية في `pcb/v3/`) ودليل الطباعة والتركيب المصوّر في `docs/assembly_guide_ar.html`.

### اللوحة المطبوعة v3 (الحالية)

اللوحة v3 مصمّمة لـ «4 نباتات + رذاذ ضباب»، وملفاتها في `pcb/v3/`:

- **أُزيل مقبس حساس التربة 3** (GPIO2) ومساره. مقابس الحساسات محفور عليها 1 و 2 و 4 و 5.
- **المخرج 3 محفور عليه «MIST»** بدل «3»: عليه توصل وحدة رذاذ الضباب 5 فولت. والعنوان المحفور «PLANT MONITOR v3».
- كل ما عدا ذلك مطابق للوحة v2: المقاس 48 × 112 مم، السماكة 2.0 مم، المسارات، مجاري الأسلاك، ثقوب التثبيت، إعدادات الطباعة وطريقة التركيب.
- القطع والكتابة المحفورة ومجاري الأسلاك على الوجه العلوي، والمسارات البارزة (للنحاس واللحام) على الوجه السفلي.
- كل مجرى سلك له ثقب في بدايته ونهايته: السلك ينزل للوجه السفلي ويُلحم مع رجل القطعة.
- سماكة 2.0 مم حتى تطلع رجل الهيدر القصيرة تحت النحاس للحام، وحلقات بيضاوية عريضة حول الثقوب حتى لا تضيع عند التقطيع.
<img src="docs/v3/assembly_1_top_3d.png" alt="اللوحة v3 مركّبة من الوجه العلوي" width="360"> <img src="docs/v3/assembly_2_bottom_3d.png" alt="اللوحة v3 من الوجه السفلي: النحاس واللحام" width="420">

- ملف طباعة جاهز لـ Creality K1C (فوهة 0.4، ABS): `pcb/v3/PlantMonitor_PCB_v3_K1C_ABS.3mf`، وملف `pcb/v3/plant_pcb_v3_print.stl`، وملفا OpenSCAD `pcb/v3/plant_pcb_v3.scad` و `pcb/v3/plant_assembly_v3.scad`، وشرح الطباعة والتركيب في `pcb/v3/اقرأني.txt`.

### اللوحة السابقة v2

<img src="docs/v2/assembly_1_top_3d.png" alt="اللوحة v2 مركّبة من الوجه العلوي" width="360"> <img src="docs/v2/assembly_2_bottom_3d.png" alt="اللوحة v2 من الوجه السفلي: النحاس واللحام" width="420">

- لوحات v2 المطبوعة من قبل تعمل مع البرنامج 1.2.0 و 1.3.0 كما هي: اترك صف الحساس 3 فارغاً بلا حساس، واستخدم المخرج 3 لوحدة رذاذ الضباب.
- ملفاتها باقية في `pcb/v2/` (ملف طباعة K1C و STL و OpenSCAD و `اقرأني.txt`)، وصور تركيبها من الوجهين في `docs/v2/`. الصور تُظهر خمسة حساسات وخمس مضخات.
- النسخة الأولى (v1) باقية في `pcb/` للمرجع.

## التوصيل (GPIO)

![مخطط التوصيل: 4 نباتات + رذاذ ضباب](docs/wiring_v12.png)

| الوظيفة | منفذ 1 (نبتة 1) | منفذ 2 (نبتة 2) | منفذ 3 (رذاذ الضباب) | منفذ 4 (نبتة 4) | منفذ 5 (نبتة 5) |
|---|---|---|---|---|---|
| خرج الحساس AOUT | GPIO4 | GPIO3 | **غير مستخدم** — GPIO2 يبقى فارغاً | GPIO1 | GPIO0 |
| المخرج (قاعدة الترانزستور عبر 470 أوم) | GPIO5 — مضخة | GPIO6 — مضخة | GPIO7 — **رذاذ الضباب** | GPIO10 — مضخة | GPIO20 — مضخة |

| الوظيفة | المنفذ |
|---|---|
| تغذية VCC لكل الحساسات (تشتغل وقت القراءة فقط) | GPIO21 |
| DHT11 أو DHT22 — DATA | GPIO9 (VCC على 3V3) |
| موجب المضخات ووحدة الرذاذ + كاثود الدايودات + موجب المكثف | 5V |
| أرضي الحساسات وحساس الجو و Emitter الترانزستورات | GND |

- حمل واحد فقط يعمل في كل مرة على خط 5 فولت: مضخة واحدة، والرذاذ يتوقف مؤقتاً أثناء عمل أي مضخة ثم يكمل.
- ترتيب أطراف الحساس على اللوحة: يسار AOUT، وسط VCC، يمين GND (ونفس الترتيب لحساس الجو: DATA، VCC، GND).
- رقم المنفذ هو ترتيب الصف على اللوحة من جهة USB: في اللوحة v3 مقابس الحساسات محفور عليها 1 و 2 و 4 و 5 (لا يوجد مقبس 3)، والمخارج 1 و 2 و MIST و 4 و 5؛ وفي اللوحة v2 الأرقام المحفورة 1 إلى 5 نفسها؛ وفي اللوحة v1 الصفوف محفور عليها M ثم 1 إلى 4، فالمنفذ 3 هو الصف المحفور عليه «2».
- منفذ بلا حساس يُكتشف تلقائياً ويُستبعد: يظهر 0٪ بلا تنبيهات ولا سقي، بدل أن يُعدّ عطلاً.

## رذاذ الضباب (المنفذ 3)

المنفذ 3 ليس نبتة. في كثير من لوحات ESP32-C3 SuperMini توجد مقاومة رفع (pull-up) على GPIO2 لأنه من أطراف الإقلاع (strapping pin)، وحساس التربة السعوي لا يستطيع التغلّب عليها، فتبقى قراءة GPIO2 عند أعلى قيمة دائماً. لذلك:

- **مدخل حساس المنفذ 3 (GPIO2) غير مستخدم:** لا توصّل به حساساً. في اللوحة v3 لا يوجد له مقبس أصلاً، وفي اللوحة v2 يبقى صفه فارغاً. ولا يصدر عنه أي تنبيه.
- **مخرج المنفذ 3 (GPIO7)** — بنفس دائرة الترانزستور NPN وعلى 5 فولت — يشغّل **وحدة رذاذ ضباب صناعي**، مثل وحدة الرذاذ بالموجات فوق الصوتية التي تعمل على 5 فولت. وصّل موجب الوحدة بالطرف + وسالبها بالطرف − في المخرج 3 (المحفور عليه MIST في اللوحة v3).
- راجع تيار وحدة الرذاذ في مواصفاتها قبل التوصيل: يجب أن يتحمّله الترانزستور المركّب على اللوحة (S8050 أو 2N2222) ومصدر USB 5 فولت الذي يغذّي اللوحة.

### أوضاع تشغيل الرذاذ (الإصدار 1.3.0)

تختار «وضع التشغيل» من التطبيق، وهو واحد من ثلاثة:

1. **يدوي:** الرذاذ يشتغل فقط عندما تضغط زره.
2. **حسب رطوبة الجو:** يبدأ عندما تنزل رطوبة الجو عن «حد البدء» الذي تختاره، ويتوقف عند «حد التوقف» (حد البدء + 3 على الأقل)، ويستريح 5 دقائق بين كل تشغيل تلقائي والذي بعده. يحتاج حساس جو يعمل (DHT11 أو DHT22).
3. **مؤقّت:** تشغيل واحد كل ساعة أو كل 2 أو 4 أو 8 ساعات. اختيار وضع مؤقّت يبدأ تشغيلاً في الحال؛ وبعد انقطاع الكهرباء يأتي أول تشغيل بعد مرور فترة كاملة.

- كل تشغيل، مهما كانت طريقة بدئه، يتوقف بنفسه بعد «مدة التشغيل»: من 1 إلى 60 دقيقة (الافتراضي 3).
- التطبيق يعرض الدقائق الباقية من التشغيل الحالي.
- الرذاذ يحتاج «تفعيل المضخات» فقط (DP 107). **لم يعد يحتاج تفعيل «السقي التلقائي»** (DP 108) كما كان في الإصدار 1.2.0.
- الرذاذ يتوقف مؤقتاً أثناء عمل أي مضخة ماء (حمل واحد في كل مرة على خط 5 فولت) ثم يكمل.

التحكم من التطبيق يتم بنقاط بيانات النبتة 3 بعد إعادة استخدامها:

| DP | الوظيفة |
|---|---|
| 113 | تشغيل / إيقاف الرذاذ؛ الجهاز يرسل الحالة الفعلية |
| 143 | مدة التشغيل **بالدقائق** (1–60، الافتراضي 3)؛ بعدها يتوقف أي تشغيل بنفسه |
| 123 | حد البدء: رطوبة الجو (٪) التي يبدأ تحتها الرذاذ في وضع «حسب رطوبة الجو» (0 = لا يبدأ بنفسه أبداً) |
| 133 | حد التوقف: رطوبة الجو (٪) التي يتوقف عندها (البرنامج يستخدم «حد البدء + 3» على الأقل) |
| 163 | وضع التشغيل، بقيم قائمة نوع النبتة الست بالترتيب: herb = يدوي، cactus = حسب رطوبة الجو، succulent = كل ساعة، flowering = كل ساعتين، tropical = كل 4 ساعات، custom = كل 8 ساعات |
| 103 | الدقائق الباقية من التشغيل الحالي (0 والرذاذ متوقف) |

- DP 173 (اسم النبتة 3) غير مستخدمة، والبتّان 2 و 7 في التنبيهات (DP 106) لا تُفعَّلان أبداً.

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
esptool --chip esp32c3 --port COMx --baud 460800 write_flash 0x0 PlantMonitor_QIO_1.3.0.bin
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
5. أضف الجهاز من تطبيق Smart Life (واي فاي 2.4 GHz، والبلوتوث مفعّل): الجهاز الجديد غير المقترن يكون في وضع الإضافة بنفسه بعد رفع البرنامج وكتابة الترخيص. لإعادة الإضافة لاحقاً احذف الجهاز من تطبيق Smart Life (الحذف يعيده إلى وضع الإضافة)، أو أرسل الأمر `reset` من المنفذ التسلسلي.
6. نفّذ المعايرة قبل الاعتماد على النسبة: من التطبيق لكل الحساسات الموصولة معاً، أو لحساس واحد بـ `cal dry N` / `cal wet N`.

## أوامر المنفذ التسلسلي

| الأمر | الوظيفة |
|---|---|
| `plant` | عرض القراءات الخام والنسب لكل الحساسات |
| `cal dry [N]` | الحساس في الهواء ← يُحفظ كـ 0٪ (N = 1 أو 2 أو 4 أو 5؛ بدون رقم = كل الحساسات الموصولة) |
| `cal wet [N]` | الحساس في الماء ← يُحفظ كـ 100٪ |
| `water <N>` | تشغيل مضخة النبتة N مرة واحدة (N = 1 أو 2 أو 4 أو 5)؛ و `water 3` يشغّل رذاذ الضباب (فعّل المضخات من التطبيق أولاً) |
| `mist on` / `mist off` | تشغيل / إيقاف رذاذ الضباب |
| `mist <0-5>` | وضع تشغيل الرذاذ: 0 يدوي (بالزر فقط)، 1 حسب رطوبة الجو، 2 إلى 5 تشغيل كل 1 / 2 / 4 / 8 ساعات |
| `auth <uuid> <authkey>` | كتابة ترخيص TuyaOpen في الجهاز |
| `reset` | فك ارتباط الجهاز من التطبيق (يعود بعدها إلى وضع الإضافة) |

## نقاط البيانات (44 DP)

</div>

| DP | Name — الاسم | Type | Mode | Range / Values | Default |
|---|---|---|---|---|---|
| 101 | Moisture plant 1 — رطوبة التربة نبتة 1 | value (%) | report | 0–100 | — |
| 102 | Moisture plant 2 — رطوبة التربة نبتة 2 | value (%) | report | 0–100 | — |
| 103 | Mist: minutes left of the current run — الدقائق الباقية من تشغيل الرذاذ | value (min) | report | 0–60 (0 = mist off) | — |
| 104 | Moisture plant 4 — رطوبة التربة نبتة 4 | value (%) | report | 0–100 | — |
| 105 | Moisture plant 5 — رطوبة التربة نبتة 5 | value (%) | report | 0–100 | — |
| 106 | Alarm — التنبيهات | bitmap | report | bit0–4 dry, bit5–9 over-watered (bit2 and bit7 are never set), bit10 soil sensor fault, bit11 too hot, bit12 air sensor fault | — |
| 107 | Pumps installed: enables the pumps and the mist — المضخات مركّبة: تفعيل المضخات والرذاذ | bool | send/report | — | false |
| 108 | Auto watering (the mist does not depend on it) — سقي تلقائي (الرذاذ لا يعتمد عليه) | bool | send/report | — | false |
| 111 | Water now plant 1 — سقي يدوي نبتة 1 | bool | send/report | — | false |
| 112 | Water now plant 2 — سقي يدوي نبتة 2 | bool | send/report | — | false |
| 113 | Mist on/off — تشغيل / إيقاف رذاذ الضباب | bool | send/report | device reports the real state | false |
| 114 | Water now plant 4 — سقي يدوي نبتة 4 | bool | send/report | — | false |
| 115 | Water now plant 5 — سقي يدوي نبتة 5 | bool | send/report | — | false |
| 121 | Dry level plant 1 — حد الجفاف نبتة 1 | value (%) | send/report | 0–100 | 35 |
| 122 | Dry level plant 2 — حد الجفاف نبتة 2 | value (%) | send/report | 0–100 | 8 |
| 123 | Mist start level: air humidity below which the mist starts in the "by air humidity" mode — حد البدء: رطوبة الجو التي يبدأ تحتها الرذاذ | value (%) | send/report | 0–100 (0 = never) | 8 |
| 124 | Dry level plant 4 — حد الجفاف نبتة 4 | value (%) | send/report | 0–100 | 8 |
| 125 | Dry level plant 5 — حد الجفاف نبتة 5 | value (%) | send/report | 0–100 | 8 |
| 131 | Over-watered level plant 1 — حد السقي الزائد نبتة 1 | value (%) | send/report | 0–100 | 90 |
| 132 | Over-watered level plant 2 — حد السقي الزائد نبتة 2 | value (%) | send/report | 0–100 | 60 |
| 133 | Mist stop level: air humidity at which the mist stops in the "by air humidity" mode — حد التوقف: رطوبة الجو التي يتوقف عندها الرذاذ | value (%) | send/report | 0–100 (firmware uses at least start + 3) | 60 |
| 134 | Over-watered level plant 4 — حد السقي الزائد نبتة 4 | value (%) | send/report | 0–100 | 60 |
| 135 | Over-watered level plant 5 — حد السقي الزائد نبتة 5 | value (%) | send/report | 0–100 | 60 |
| 141 | Pump time plant 1 — مدة السقي نبتة 1 | value (s) | send/report | 1–60 | 5 |
| 142 | Pump time plant 2 — مدة السقي نبتة 2 | value (s) | send/report | 1–60 | 3 |
| 143 | Mist run duration: every run stops by itself after it — مدة تشغيل الرذاذ: بعدها يتوقف أي تشغيل بنفسه | value (**min**) | send/report | 1–60 | 3 |
| 144 | Pump time plant 4 — مدة السقي نبتة 4 | value (s) | send/report | 1–60 | 3 |
| 145 | Pump time plant 5 — مدة السقي نبتة 5 | value (s) | send/report | 1–60 | 3 |
| 146 | Min. gap between waterings — الفاصل الأدنى بين مرات السقي | value (min) | send/report | 10–1440 | 360 |
| 147 | Reading interval — فترة القراءة | value (min) | send/report | 1–60 | 1 |
| 148 | Calibrate — المعايرة | enum | send/report | none, dry_all, wet_all, reset | none |
| 149 | Air temperature — حرارة الجو | value (°C) | report | DHT11 / DHT22 | — |
| 150 | Air humidity — رطوبة الجو | value (%) | report | DHT11 / DHT22 | — |
| 151 | Heat alert — حد تنبيه الحر الشديد | value (°C) | send/report | 25–55 | 38 |
| 161 | Plant type 1 — نوع نبتة 1 | enum | send/report | herb, cactus, succulent, flowering, tropical, custom | herb |
| 162 | Plant type 2 — نوع نبتة 2 | enum | send/report | (same) | succulent |
| 163 | Mist mode — وضع تشغيل الرذاذ | enum | send/report | (same six values, in order) herb = button only, cactus = by air humidity, succulent = every 1 h, flowering = every 2 h, tropical = every 4 h, custom = every 8 h | herb (button only) |
| 164 | Plant type 4 — نوع نبتة 4 | enum | send/report | (same) | cactus |
| 165 | Plant type 5 — نوع نبتة 5 | enum | send/report | (same) | cactus |
| 171 | Plant name 1 — اسم نبتة 1 | string | send/report | ≤ 64 bytes UTF-8 | نعناع |
| 172 | Plant name 2 — اسم نبتة 2 | string | send/report | ≤ 64 bytes UTF-8 | هاورثيا |
| 173 | Unused (name of plant 3) — غير مستخدمة (اسم النبتة 3) | string | send/report | ≤ 64 bytes UTF-8 | صبار 1 |
| 174 | Plant name 4 — اسم نبتة 4 | string | send/report | ≤ 64 bytes UTF-8 | صبار 2 |
| 175 | Plant name 5 — اسم نبتة 5 | string | send/report | ≤ 64 bytes UTF-8 | صبار 3 |

<div dir="rtl">

نقاط البيانات الـ 44 باقية كلها في منتج Tuya؛ نقاط النبتة 3 صارت للرذاذ (103، 113، 123، 133، 143، 163) أو غير مستخدمة (173) كما في الجدول.

أنواع النباتات (161 و 162 و 164 و 165): herb = عشبية، cactus = صبار، succulent = عصارية، flowering = مزهرة، tropical = استوائية، custom = مخصص. اختيار النوع يضبط حد الجفاف / حد السقي الزائد تلقائياً: عشبية 35/85، صبار 8/55، عصارية 12/60، مزهرة 30/80، استوائية 40/85، مخصص بدون تغيير.

## الحقوق والترخيص

- البرنامج والكود (`src/` وملفات البناء): ترخيص MIT — انظر [LICENSE](LICENSE).
- تصميم اللوحة والوثائق (`pcb/` و `docs/`): CC BY-NC-SA 4.0 (استخدام غير تجاري مع ذكر المصدر) — انظر [LICENSE-hardware.md](LICENSE-hardware.md).
- Tuya و Smart Life و TuyaOpen علامات تجارية لأصحابها.

© 2026 على تكّة · [alatekka.com](https://alatekka.com)

</div>

---

## English

# Plant Monitor

**Know when your plants are thirsty — 4 plants + mist maker in the Smart Life app.** With the optional pumps, it waters them itself; with the optional mist maker, it humidifies the air around them.

ESP32-C3 SuperMini on a board you print yourself (ABS + copper tape), controlled from the Smart Life app (Tuya, TuyaOpen C SDK).

> **Firmware 1.3.0 — 4 plants + a mist maker with three operating modes.** Plants use sockets 1, 2, 4 and 5. **Socket 3 is not a plant:** many ESP32-C3 SuperMini boards have a pull-up resistor on GPIO2 (a boot strapping pin), and a capacitive soil sensor cannot overcome it, so GPIO2 always reads full scale. The sensor input of socket 3 (GPIO2) is therefore not used, and its pump output (GPIO7) switches a **mist maker** instead. New in 1.3.0: you pick the mist mode in the app (button only, by air humidity, or timer), every run stops by itself after the run duration, and automatic mist **no longer needs "automatic watering"** — "pumps enabled" is enough. **The current printed board, v3,** has no soil socket 3, and output 3 is engraved "MIST" (see "Printed board" and "Mist maker" below).

- Project page: [alatekka.com/project/plant-monitor](https://alatekka.com/project/plant-monitor)
- YouTube video: https://youtu.be/I9Vq00UjXoM

### Features
1. **Soil moisture for 4 plants** — a capacitive sensor per plant, 0–100 %, powered only while reading so it lasts longer. A socket with no sensor plugged in is detected automatically and left out (0 %, no alerts, no watering).
2. **A name and type per plant** — name it in Arabic, pick a type and the dry / over-watered limits are set for you.
3. **Clear status and alerts** — needs water, great, too wet, offline; alerts for dry soil, over-watering or a sensor fault.
4. **Air temperature and humidity** — DHT11 or DHT22 (auto-detected), with a heat alert.
5. **Manual or automatic watering (optional)** — up to 4 small 3–5 V pumps: 1–60 s per run, a minimum gap between runs, one pump at a time.
6. **Mist maker (optional)** — a 5 V mist module on the output of socket 3, with three modes you pick in the app: button only, by air humidity (starts below a level you choose, stops at another), or timer (a run every 1, 2, 4 or 8 hours). Every run stops by itself after the run duration (1–60 minutes), and the app shows the minutes left.
7. **Per-sensor calibration** — air = 0 %, water = 100 % from the app. Calibration, thresholds, names and the pairing are all kept across a power cut.

> Calibration from the app covers all connected sensors together (up to 4); to calibrate a single sensor use the serial console: `cal dry N` in air, then `cal wet N` in water (N = 1, 2, 4 or 5).

### What you need (honest limits)
1. The pumps and the mist maker are optional; without them the device monitors and alerts only.
2. A Tuya developer account and one TuyaOpen license (UUID + AuthKey) per device. Tuya currently gives two free trial licenses (per Tuya).
3. 2.4 GHz Wi-Fi only, Bluetooth on in the phone while adding the device; the app needs internet.
4. Calibrate every sensor before trusting the percentage; it is approximate and depends on the soil.
5. A DIY project (printing, soldering, assembly), not a finished product. The DHT11 is approximate.
6. 4 plants, not 5: the sensor input of socket 3 (GPIO2) cannot read a soil sensor on many ESP32-C3 SuperMini boards (pull-up on a strapping pin), so it is not used and its output drives the mist maker. Board v3 has no soil socket 3 at all; on board v2 sensor row 3 stays empty.

### Quick start: ready-made firmware
The release asset `plant-monitor-esp32c3.bin` in [Releases](https://github.com/alatekka-dev/PlantMonitor/releases/latest) contains **no license**; every user enters their own TuyaOpen license. The ready-made firmware uses alatekka's Tuya product (PID `ztdor6lg1yiwvkbs`), so you only need your own license; creating your own PID is only needed for a custom build.

**Easiest (recommended):** open [alatekka.com/project/plant-monitor](https://alatekka.com/project/plant-monitor) in Chrome or Edge on a computer, plug in the board, then (1) install the firmware from the browser, (2) enter your UUID and AuthKey in the form — sent to the board over Web Serial, they stay in your browser, (3) add the device in Smart Life — a new, unpaired device is in pairing mode by itself, no button to press, (4) calibrate in the app (all connected sensors together) or one sensor over serial with `cal dry N` / `cal wet N`.

**Manual (alternative):** flash `plant-monitor-esp32c3.bin` at 0x0 (`esptool --chip esp32c3 --port COMx --baud 460800 write_flash 0x0 plant-monitor-esp32c3.bin`), type `auth <UUID> <AUTHKEY>` in a serial monitor, reboot, pair in Smart Life (a new, unpaired device is in pairing mode by itself after flashing and licensing; to pair again later, remove the device in the Smart Life app, which resets it), calibrate.

**Troubleshooting**
- Port not found: use a USB *data* cable, or hold BOOT while plugging in.
- Pairing fails: 2.4 GHz Wi-Fi only, Bluetooth on in the phone, and the license written to the board. If the device was paired before, remove it in the Smart Life app (that resets it to pairing mode) and add it again. Pressing RST three times no longer enters pairing mode: that reset is disabled so the device keeps its pairing across power cuts.
- Reading stuck at 0 % or 100 %: calibrate that sensor over serial (`cal dry N`, then `cal wet N`) or check its wiring (AOUT, VCC, GND). A socket where no sensor is detected shows 0 %, and socket 3 is not a plant (it is the mist maker).
- Mist does not run: check that "pumps enabled" is on in the app (automatic watering is not needed for the mist). The "by air humidity" mode needs a working air sensor and a start level above 0, and rests 5 minutes between automatic runs. In a timer mode, after a power cut the first run comes one period later. The mist also pauses while a pump is running.

### Hardware
ESP32-C3 SuperMini, 4 × capacitive soil moisture sensor (v1.2) on sockets 1, 2, 4 and 5 (socket 3 gets no sensor), DHT11 or DHT22 (auto-detected); per optional pump (up to 4): 3–5 V mini pump (runs on 5 V USB), NPN transistor (S8050/2N2222), 470 Ω base resistor, 1N4007/1N5819 diode; optional 5 V mist maker module (e.g. an ultrasonic mist maker module) on output 3 (engraved MIST on board v3), with the same transistor, resistor and diode; one 470 µF/10 V capacitor on 5 V. Board sources in `pcb/` (current board in `pcb/v3/`), illustrated Arabic guide in `docs/assembly_guide_ar.html`.

**Printed board v3 (current):** designed for "4 plants + mist maker"; files in `pcb/v3/`. Compared with v2, the soil header of socket 3 (GPIO2) and its trace are removed, the soil sockets are engraved 1, 2, 4, 5, output 3 is engraved "MIST" instead of "3" (the 5 V mist maker goes there), and the title engraving reads "PLANT MONITOR v3". Everything else is identical to v2: 48 × 112 mm, 2.0 mm thick, the traces, wire grooves, mounting holes, print settings and assembly method. Parts, engraved outlines and wire grooves are on top; raised copper-tape traces on the bottom (solder side). Every wire groove has a hole at each end so the wire drops through and is soldered next to the part's leg. 2.0 mm thick so standard header pins reach the solder side; wide oval pads that survive slicing. Ready-to-print Creality K1C 0.4 / ABS project `pcb/v3/PlantMonitor_PCB_v3_K1C_ABS.3mf`, STL `pcb/v3/plant_pcb_v3_print.stl`, OpenSCAD sources `pcb/v3/plant_pcb_v3.scad` and `pcb/v3/plant_assembly_v3.scad`, and Arabic print and assembly notes in `pcb/v3/اقرأني.txt`.

<img src="docs/v3/assembly_1_top_3d.png" alt="Board v3 assembled, top" width="360"> <img src="docs/v3/assembly_2_bottom_3d.png" alt="Board v3 bottom: copper and solder" width="420">

**Previous board v2:** v2 boards that are already printed still work with firmware 1.2.0 and 1.3.0 as they are: leave sensor row 3 empty and use output 3 for the mist maker. Its files stay in `pcb/v2/` (K1C print project, STL, OpenSCAD sources), with assembly renders of both faces in `docs/v2/`; the renders show five sensors and five pumps. v1 stays in `pcb/` for reference.

### Wiring

![Wiring diagram: 4 plants + mist maker](docs/wiring_v12.png)
| Function | Socket 1 (plant 1) | Socket 2 (plant 2) | Socket 3 (mist maker) | Socket 4 (plant 4) | Socket 5 (plant 5) |
|---|---|---|---|---|---|
| Sensor AOUT | GPIO4 | GPIO3 | **unused** — GPIO2 left unconnected | GPIO1 | GPIO0 |
| Output (NPN base via 470 Ω) | GPIO5 — pump | GPIO6 — pump | GPIO7 — **mist maker** | GPIO10 — pump | GPIO20 — pump |

Sensor VCC (all sensors, switched) → **GPIO21** · DHT11/DHT22 DATA → **GPIO9** (VCC 3V3) · pumps, mist maker + diode cathodes + capacitor → 5V · one load at a time on the 5 V rail (one pump; the mist pauses while a pump runs).

The socket number is the row's position counted from the USB end: on board v3 the soil sockets are engraved 1, 2, 4, 5 (there is no socket 3) and the outputs 1, 2, MIST, 4, 5; board v2 is engraved 1–5; board v1 is engraved M, 1–4, so socket 3 is the row engraved "2". A socket with no sensor plugged in is detected automatically and left out (0 %, no alerts, no watering) instead of raising a sensor fault.

### Mist maker (socket 3)
Socket 3 is not a plant. Many ESP32-C3 SuperMini boards have a pull-up resistor on GPIO2 (a boot strapping pin); a capacitive soil sensor cannot overcome it, so GPIO2 always reads full scale. Therefore:
- **The sensor input of socket 3 (GPIO2) is not used** — plug no sensor in there. Board v3 has no socket for it; on board v2 its row stays empty. It never raises an alert.
- **The output of socket 3 (GPIO7)** — same NPN transistor driver, 5 V — switches a **mist maker / artificial fog module**, e.g. a 5 V ultrasonic mist maker module. Connect the module's + to the + pin and its − to the − pin of output 3 (engraved MIST on board v3).
- Check the module's current rating before connecting it: the transistor fitted on the board (S8050 or 2N2222) and the 5 V USB supply must both be able to carry it.

**Mist modes (firmware 1.3.0).** You pick the mode in the app; there are three ways to run the mist:

1. **Button only:** the mist runs only when you press its button.
2. **By air humidity:** it starts when the air humidity falls below a start level you choose and stops at a stop level (at least start + 3), with a 5-minute rest between automatic runs. Needs a working air sensor (DHT11/DHT22).
3. **Timer:** one run every 1, 2, 4 or 8 hours. Choosing a timer mode starts a run immediately; after a power cut the first run comes one period later.

- Every run, however it started, stops by itself after the run duration: 1–60 minutes (default 3).
- The app shows the minutes left of the current run.
- The mist only needs "pumps enabled" (DP 107). It **no longer needs "automatic watering"** (DP 108), as it did in 1.2.0.
- The mist pauses while a water pump runs (one load at a time on the 5 V rail), then carries on.

The data points of plant 3 are reused for the mist maker:

| DP | Meaning |
|---|---|
| 113 | Mist on/off; the device reports the real state |
| 143 | Run duration in **minutes** (1–60, default 3); every run stops by itself after it |
| 123 | Start level: air humidity (%) below which the mist starts in the "by air humidity" mode (0 = never) |
| 133 | Stop level: air humidity (%) at which it stops (the firmware uses at least start + 3) |
| 163 | Mode, using the six values of the plant-type list in order: herb = button only, cactus = by air humidity, succulent = every 1 h, flowering = every 2 h, tropical = every 4 h, custom = every 8 h |
| 103 | Minutes left of the current run (0 while the mist is off) |

- DP 173 (name of plant 3) is unused; bits 2 and 7 of the alarm bitmap (DP 106) are never set.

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
esptool --chip esp32c3 --port COMx --baud 460800 write_flash 0x0 PlantMonitor_QIO_1.3.0.bin
```

### TuyaOpen license and PID
1. PID — custom builds only (the ready-made firmware uses alatekka's PID `ztdor6lg1yiwvkbs`): on [platform.tuya.com](https://platform.tuya.com) create a Wi-Fi + BLE product, add the 44 DPs from the table above and put its PID in `TUYA_PRODUCT_ID` (`src/tuya_config.h`).
2. Get a TuyaOpen license (UUID + AuthKey) from [Purchase → TuyaOpen](https://platform.tuya.com/purchase/index?type=6) → *License Pickup List*.
3. Write it over serial: `auth <UUID> <AUTHKEY>` in the monitor, then reboot. It is stored in flash and takes priority over a compiled-in value. Or compile it in via the git-ignored `src/tuya_config_secrets.h` — **then never publish that .bin**, it contains your license.
4. Add the device in Smart Life (2.4 GHz Wi-Fi, Bluetooth on). A new, unpaired device is in pairing mode by itself after flashing and licensing. To pair again later, remove the device in the Smart Life app (that resets it), or send `reset` over serial.
5. Calibrate: from the app for all connected sensors together, or one sensor with `cal dry N` / `cal wet N`.

### Serial commands
`plant` (readings) · `cal dry|wet [N]` (N = 1, 2, 4 or 5; no number = all connected sensors) · `water <N>` (pump of plant N; `water 3` switches the mist on) · `mist on` / `mist off` · `mist <0-5>` (mist mode: 0 button only, 1 by air humidity, 2–5 a run every 1 / 2 / 4 / 8 hours) · `auth <uuid> <authkey>` · `reset` (unbind; the device goes back to pairing mode).

### Project layout
```
src/      application (plant.c = sensors/pumps/mist/DPs, tuya_main.c = Tuya client, cli_cmd.c = serial commands)
pcb/      OpenSCAD sources + STL of the 3D-printed copper-tape board (v1); pcb/v3/ = v3 (current) + K1C print project; pcb/v2/ = v2 (previous)
docs/     Arabic print & assembly guide and images; docs/v3/ = v3 assembly renders; docs/v2/ = v2 assembly renders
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
