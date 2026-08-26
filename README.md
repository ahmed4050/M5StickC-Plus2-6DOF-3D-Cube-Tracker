# 🎲 متتبع المكعب ثلاثي الأبعاد - 6DOF

[![Platform](https://img.shields.io/badge/Platform-M5StickC%20Plus2-blue)](https://m5stack.com/)
[![Language](https://img.shields.io/badge/Language-C%2B%2B%20%7C%20JavaScript-orange)](https://www.arduino.cc/)
[![3D](https://img.shields.io/badge/3D-Three.js-black)](https://threejs.org/)

## 📋 نظرة عامة

نظام تتبع حركي ثلاثي الأبعاد يستشعر اتجاه جهاز **M5StickC Plus2** ويعرض مكعباً دواراً في الوقت الحقيقي على شاشة الجهاز ومتصفح الويب.

## 🎯 الفكرة

يستخدم مستشعرات **6 محاور** (مسرع + جيروسكوب + مغناطيس) لتحديد اتجاه الجهاز وتحويل حركته إلى دوران مكعب ثلاثي الأبعاد.

## ⭐ المميزات

### 📊 تتبع الحركة
- **6DOF** (6 Degrees of Freedom)
- مسرع ثلاثي المحاور (X, Y, Z)
- جيروسكوب ثلاثي المحاور (X, Y, Z)
- مغناطيس ثلاثي المحاور (Yaw)

### 🖥️ العرض المزدوج
- شاشة OLED على الجهاز
- متصفح الويب (Three.js / WebGL)

### 🌐 API
- HTTP REST API
- JSON endpoint (/sensors)
- تحديث كل 100ms

### ⚙️ الإعدادات
- منطقة ميتة قابلة للتعديل
- حساسية قابلة للتعديل
- إعادة ضبط إلى الصفر (زر A)

## 🔌 التوصيل

```
M5StickC Plus2
├── IMU (6DOF) → مدمج في الجهاز
├── WiFi       → للاتصال بالمتصفح
└── OLED       → العرض المحلي
```

## 🚀 التشغيل

```bash
# استنساخ المستودع
git clone https://github.com/ahmed4050/M5StickC-Plus2-6DOF-3D-Cube-Tracker.git

# فتح في PlatformIO
# رفع الكود على M5StickC Plus2

# الاتصال بالجهاز
# فتح المتصفح: http://m5stack.local
```

## 📱 الواجهة

```
┌────────────────────────────┐
│     3D Cube Tracker        │
├────────────────────────────┤
│                            │
│         ┌──────┐           │
│        /      /│           │
│       /  1   / │           │
│      └──────┘  │           │
│      │      │  │           │
│      │  6   │ /            │
│      │      │/             │
│      └──────┘              │
│                            │
├────────────────────────────┤
│  X: 0.12  Y: -0.45  Z: 0.78│
│  Roll: 15°  Pitch: -25°   │
└────────────────────────────┘
```

## 🛠️ المتطلبات

- M5StickC Plus2
- PlatformIO
- متصفح ويب حديث

## 📚 المراجع

- [Three.js Documentation](https://threejs.org/docs/)
- [M5StickC Plus2 IMU](https://docs.m5stack.com/en/core/stickc_plus2)

## 👨‍💻 المؤلف

**Ahmed Al-Qassabi** - [GitHub](https://github.com/ahmed4050)

## 📄 الرخصة

هذا المشروع مرخص بموجب رخصة MIT.
