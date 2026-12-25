مشروع University IT Support Management System - Phase 2
إعداد Visual Studio 2026 و C++17

محتويات المشروع
- include: ملفات الهيدر.
- src: ملفات الكود الأساسية.
- tests: اختبارات Ticket وTechnician وPhase 2.
- sample_input.txt: ملف الإدخال الافتراضي.
- tests/phase2_professor_sample.txt: مثال الدكتور.
- Phase_1_2_Visual_Studio.sln: ملف الحل الخاص بـ Visual Studio 2026.

فتح وبناء المشروع على Visual Studio 2026
1. فك ضغط المجلد بالكامل.
2. افتح Phase_1_2_Visual_Studio.sln.
3. اختر Debug و x64.
4. اختر Build ثم Build Solution أو اضغط Ctrl+Shift+B.
5. شغّل باستخدام Ctrl+F5.
6. عند التشغيل اختر I للوضع التفاعلي أو S للوضع الصامت.
7. أدخل اسم ملف الإدخال واسم ملف الإخراج. اضغط Enter لاستخدام الأسماء الافتراضية:
   - Input: sample_input.txt
   - Output: output.txt

المكونات المطلوبة
- Workload: Desktop development with C++.
- MSVC v145 x64/x86 Build Tools.
- Windows 10/11 SDK.

ملف المشروع مضبوط على Visual Studio 2026 (Solution Version 18) وPlatform Toolset v145. إذا ظهر خطأ بأن v145 غير مثبت، افتح Visual Studio Installer ثم Modify ثم Individual components وثبّت أحدث MSVC Build Tools for x64/x86.

تشغيل ملف إدخال مختلف
البرنامج يقرأ sample_input.txt افتراضياً من مجلد المشروع.
لتشغيل ملف آخر، اكتب اسمه عند سؤال Input file name أثناء التشغيل.
يمكن أيضاً وضع اسم ملف الإدخال واسم ملف الإخراج كوسيطين عند التشغيل؛ سيظهران كقيم افتراضية ويمكن الضغط على Enter للاحتفاظ بهما.
يُطلب اسم ملف الإخراج من المستخدم، والاسم الافتراضي هو output.txt.

ترتيب الأحداث في كل دقيقة
1. إنهاء الخدمات التي حان وقت انتهائها وتحرير الفنيين.
2. إدخال التذاكر التي QT الخاص بها يساوي الدقيقة الحالية مع الحفاظ على ترتيب الملف.
3. تنفيذ الإلغاءات التي CT الخاص بها يساوي الدقيقة الحالية مع الحفاظ على ترتيب الملف.
4. إسناد UR حسب PR تنازلياً ثم QT وRID تصاعدياً، ثم SR بنظام FCFS باستخدام ST، ثم NR بنظام FCFS باستخدام GT.
5. في Interactive Mode يتم عرض الحالة وانتظار Enter.
6. تعرض الشاشة أرقام التذاكر التي تم إلغاؤها وقُبل إلغاؤها، وليس العدد فقط.

قواعد الفنيين
- NR: فني GT فقط.
- SR: فني ST فقط.
- UR: تجربة GT أولاً ثم ST.
- اختيار أصغر Technician ID متاح ومؤهل.
- أرقام ST تسبق أرقام GT.

ملفات الاختبارات
توجد اختبارات Ticket وTechnician وPhase 2 Integration داخل مجلد tests.
تم التحقق من مجموعات الاختبار الثلاث باستخدام GCC C++17 في بيئة التجهيز.

حالة التحقق
تم بناء وتشغيل التطبيق ومجموعات الاختبار باستخدام GCC C++17 في بيئة التجهيز، بما في ذلك مثال الدكتور. ملف Visual Studio مضبوط على v145، لكن يلزم تأكيد MSVC Build من جهاز Windows الذي يحتوي على Visual Studio 2026.
