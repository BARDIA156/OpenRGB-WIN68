# پلاگین OpenRGB برای AULA WIN68

**[English](README.md)**

![لوگوی پروژه](assets/Logo.png)

کیبورد **AULA WIN68 HE** را به **OpenRGB** متصل کنید و نورش را با سایر دستگاه‌های RGB هماهنگ کنید. نسخهٔ Windows x64 برای OpenRGB 1.0 ساخته می‌شود.

## ویژگی‌ها

- افکت‌های داخلی کیبورد با کنترل روشنایی و سرعت.
- حالت **Direct** برای تنظیم رنگ هر کلید و استفاده از OpenRGBEffectsPlugin.
- نام واقعی کلیدها و نمایش چیدمان کیبورد در **Toggle LED View**.
- اتصال دوبارهٔ خودکار USB، بدون نیاز به بستن OpenRGB یا زدن **Rescan**.
- خواندن افکت داخلی فعال و تنظیماتش از کیبورد هنگام شروع OpenRGB یا اتصال دوباره.
- نمایش تغییر افکت، روشنایی و سرعت با میان‌برهای **Fn** در صفحهٔ **Devices**، بدون ارسال درخواست دوره‌ای.
- حفظ مقدار روشنایی هنگام خاموش و روشن کردن نور با **Fn+Space**.

> [!NOTE]
> به‌روزرسانی خیلی سریع رنگ تک‌تک کلیدها ممکن است باعث جا افتادن یا گیر کردن کلیدها شود. اگر هنگام تایپ یا بازی چنین رفتاری دیدید، از یکی از افکت‌های داخلی کیبورد استفاده کنید.

## ویدیوی نمایشی

[![مشاهدهٔ ویدیوی نمایشی](https://img.youtube.com/vi/DybYsERCELA/maxresdefault.jpg)](https://youtu.be/DybYsERCELA)

## نصب

1. فایل ZIP مخصوص Windows x64 را از [Releases](https://github.com/BARDIA156/OpenRGB-WIN68/releases) دانلود و استخراج کنید.
2. OpenRGB را ببندید و فایل `OpenRGB-WIN68.dll` را در پوشهٔ `plugins` قرار دهید. مسیر معمول `C:\Program Files\OpenRGB\plugins` است. اگر نسخهٔ قبلی نصب است، DLL پلاگین را جایگزین کنید.
3. OpenRGB را باز کنید و در **Devices**، گزینهٔ **AULA WIN 68 HE** را انتخاب کنید.

اگر مشکلی دیدید، در بخش [Issues](https://github.com/BARDIA156/OpenRGB-WIN68/issues) گزارش کنید.

پلاگین از `hidapi-hotplug.dll` خود OpenRGB استفاده می‌کند. اگر نسخهٔ قبلی یک کپی اضافه در `plugins` گذاشته، فقط همان کپی اضافه را می‌توانید بردارید. فایل کنار `OpenRGB.exe` باید باقی بماند.

## ساخت از سورس

1. از مخزن Fork بگیرید و در صورت نیاز، گردش‌کارها را در **Actions** فعال کنید.
2. گردش‌کار **Build AULA WIN68 HE plugin** را باز کنید و **Run workflow** را بزنید.
3. پس از بیلد موفق، فایل ZIP را از **Artifacts** بگیرید. نام خروجی از الگوی `OpenRGB-WIN68-v<version>-x64` پیروی می‌کند.

فایل بیلد در مسیر `.github/workflows/build-plugin.yml` قرار دارد و پلاگین را با شاخهٔ `release_1.0` از OpenRGB، به‌همراه Qt 6.8.3 و MSVC 2022، می‌سازد.

## قدردانی

از **MrWhosNexus** بابت پروژهٔ [Aether-HE](https://github.com/MrWhosNexus/Aether-HE) و پژوهشی که به ساخت این پلاگین کمک کرد، سپاسگزاریم.

---

ساخته‌شده با ❤️ و 🍵 توسط **BARDIA156**
