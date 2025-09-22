# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2025-09-22

### Added
- Initial release of M5StickC Plus2 6DOF 3D Cube Tracker
- Real-time 3D cube visualization using IMU sensors
- WiFi web interface with Three.js 3D rendering
- 6DOF motion tracking (3-axis accelerometer, gyroscope, magnetometer)
- Arabic/RTL web interface design
- Numbered cube faces (1-6) with different colors
- Real-time sensor data dashboard
- Magnetometer-based Z-axis (Yaw) rotation
- Device screen 3D wireframe cube display
- HTTP REST API for sensor data
- Reset functionality for rotation calibration
- Responsive web design for mobile and desktop
- Comprehensive sensor filtering and noise reduction
- Dynamic network name display
- PlatformIO project structure

### Technical Features
- M5Unified library integration v0.1.17
- ESP32-PICO-V3-02 optimized configuration
- Three.js WebGL 3D rendering
- Real-time WebSocket-like HTTP streaming
- 100ms update rate for smooth visualization
- Perspective projection mathematics
- Quaternion-free rotation calculations
- Dead zone filtering for sensor noise
- Exponential smoothing filters
- DoubleSide material rendering for complete cube visibility

### Supported Hardware
- M5StickC Plus2 (ESP32-PICO-V3-02)
- Built-in 6-axis IMU sensor
- 240x135 TFT display
- WiFi connectivity

### Documentation
- Comprehensive README with setup instructions
- API documentation for HTTP endpoints
- Technical specifications and configuration options
- Contributing guidelines
- MIT license

## [Unreleased]

### Planned Features
- Calibration wizard for magnetometer
- Data logging to SD card
- Bluetooth connectivity option
- Multiple cube visualization modes
- Custom texture support for cube faces
- Mobile app companion
- Real-time data export (CSV, JSON)
- Advanced sensor fusion algorithms