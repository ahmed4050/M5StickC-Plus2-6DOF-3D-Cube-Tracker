# M5StickC Plus2 6DOF 3D Cube Tracker

[![PlatformIO](https://img.shields.io/badge/PlatformIO-Compatible-orange)](https://platformio.org/)
[![M5Unified](https://img.shields.io/badge/M5Unified-v0.1.17-blue)](https://github.com/m5stack/M5Unified)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

## 📖 Description

A real-time 3D cube visualization system using M5StickC Plus2's 6-axis IMU sensor (3-axis accelerometer, 3-axis gyroscope, and 3-axis magnetometer). The project displays a 3D cube that rotates in real-time based on the device's orientation, with both on-device display and web-based visualization using Three.js.

**العربية:** نظام تتبع مكعب ثلاثي الأبعاد في الوقت الفعلي باستخدام حساسات M5StickC Plus2. يعرض مكعباً ثلاثي الأبعاد يدور حسب اتجاه الجهاز.

## ✨ Features

- **Real-time 3D Cube Visualization**: Interactive cube that follows device rotation
- **6DOF Motion Tracking**: Full 6 degrees of freedom using IMU sensors
- **Dual Display Mode**: Both device screen and web browser visualization  
- **WiFi Web Interface**: Real-time sensor data streaming via HTTP
- **Magnetometer Compass**: Z-axis (Yaw) rotation using magnetometer
- **Numbered Cube Faces**: Each face labeled with numbers 1-6
- **Responsive Web Design**: Modern Arabic/RTL web interface
- **Sensor Data Dashboard**: Live accelerometer, gyroscope, and magnetometer readings

## 🛠️ Hardware Requirements

- **M5StickC Plus2** (ESP32-PICO-V3-02)
- Built-in 6-axis IMU sensor
- WiFi connectivity

## 📦 Software Dependencies

- **PlatformIO** (recommended IDE)
- **Arduino Framework** for ESP32
- **M5Unified Library** v0.1.17+
- **WiFi Library** (built-in)
- **WebServer Library** (built-in)

## 🚀 Quick Start

### 1. Clone Repository

```bash
git clone https://github.com/ahmed4050/M5StickC-Plus2-6DOF-3D-Cube-Tracker.git
cd M5StickC-Plus2-6DOF-3D-Cube-Tracker
```

### 2. Configure WiFi
Edit `src/main.cpp` and update your WiFi credentials:
```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

### 3. Build and Upload
```bash
platformio run --target upload
```

### 4. Access Web Interface
1. Open Serial Monitor to get device IP address
2. Connect to the same WiFi network
3. Open browser and navigate to device IP address

## 🎮 Usage

### Device Controls
- **Button A**: Reset rotation to zero position
- **Physical Movement**: Rotate device to see cube movement

### Web Interface Features
- **3D Cube Visualization**: Real-time cube rotation
- **Sensor Data Dashboard**: Live IMU readings
- **Reset Button**: Reset cube rotation
- **Animation Toggle**: Pause/resume animation

## 📊 Technical Details

### Sensor Configuration
- **Accelerometer**: Measures gravity direction for tilt sensing (X, Y axes)
- **Magnetometer**: Provides compass heading for yaw rotation (Z axis)
- **Gyroscope**: Displays angular velocity (diagnostic purposes)

### Communication Protocol
- **HTTP REST API**: `/sensors` endpoint provides JSON data
- **Update Rate**: 100ms refresh interval
- **Data Format**: JSON with rotation angles and sensor readings

### 3D Rendering
- **Device Display**: Custom wireframe cube with perspective projection
- **Web Display**: Three.js WebGL with textured cube faces
- **Coordinate System**: Right-handed coordinate system (X=Roll, Y=Pitch, Z=Yaw)

## 🔧 Configuration Options

### Sensor Sensitivity
```cpp
float deadZone = 0.1;      // Accelerometer noise threshold
float sensitivity = 1.0;   // Overall sensitivity multiplier
```

### Magnetometer Settings
```cpp
float magDeadZone = 5.0;   // Magnetometer noise threshold (μT)
float alpha = 0.8;         // Smoothing factor (0.0-1.0)
```

## 📡 API Reference

### GET /sensors
Returns real-time sensor data in JSON format:
```json
{
  "rotX": 15.2,
  "rotY": -8.7,
  "rotZ": 45.3,
  "accelX": 0.15,
  "accelY": -0.08,
  "accelZ": 0.98,
  "gyroX": 0.05,
  "gyroY": -0.02,
  "gyroZ": 0.12,
  "magX": 25.6,
  "magY": -18.3,
  "magZ": 42.1,
  "networkName": "WiFi_Network"
}
```

### POST /reset
Resets all rotation values to zero.

## 🎯 Applications

- **Motion Capture**: Device orientation tracking
- **Educational Tool**: 3D rotation and sensor physics demonstration  
- **Robotics**: IMU sensor data visualization
- **Game Development**: Motion controller input
- **Engineering**: Tilt and orientation measurement

## 🤝 Contributing

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- **M5Stack** for the excellent M5StickC Plus2 hardware
- **Three.js** community for the 3D rendering library
- **PlatformIO** for the development platform
- **ESP32** community for Arduino framework support

## 📞 Contact

- **GitHub Issues**: [Report bugs or request features](https://github.com/ahmed4050/M5StickC-Plus2-6DOF-3D-Cube-Tracker/issues)
- **Discussions**: [Community discussions](https://github.com/ahmed4050/M5StickC-Plus2-6DOF-3D-Cube-Tracker/discussions)

## 🏷️ Tags

`M5StickC` `ESP32` `IMU` `3D-Visualization` `Motion-Tracking` `6DOF` `Three.js` `WebGL` `IoT` `Arduino` `PlatformIO` `Real-time` `Sensor-Fusion`

---

**Made with ❤️ for the maker community**