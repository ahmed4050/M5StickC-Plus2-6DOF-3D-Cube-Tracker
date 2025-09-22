
/**
 * @file main.cpp
 * @brief M5StickC Plus2 3D Cube Display with Web Interface
 * @author Modified for M5Unified compatibility
 * @version 1.0
 * @date 2025-09-22
 *
 * @description: 3D cube visualization on device and web browser
 * @hardware: M5StickC Plus2
 * @dependencies: M5Unified, WiFi, WebServer
 */

#include <M5Unified.h>
#include <WiFi.h>
#include <WebServer.h>
#include <math.h>

// M5StickC Plus2 Hardware Configuration
#define HOLD_PIN 4         // Critical: Keep power on

// WiFi Configuration
const char* ssid = "ALQASSABI2211";      // اسم الشبكة
const char* password = "ahmed  22112211";    // كلمة المرور


// Web server on port 80
WebServer server(80);

// 3D Math structures
struct Point3D {
    float x, y, z;
};

struct Point2D {
    int x, y;
};

// 3D Cube vertices (centered around origin)
Point3D cubeVertices[8] = {
    {-30, -30, -30}, // 0
    { 30, -30, -30}, // 1
    { 30,  30, -30}, // 2
    {-30,  30, -30}, // 3
    {-30, -30,  30}, // 4
    { 30, -30,  30}, // 5
    { 30,  30,  30}, // 6
    {-30,  30,  30}  // 7
};

// Cube edges (which vertices to connect)
int cubeEdges[12][2] = {
    {0, 1}, {1, 2}, {2, 3}, {3, 0}, // back face
    {4, 5}, {5, 6}, {6, 7}, {7, 4}, // front face
    {0, 4}, {1, 5}, {2, 6}, {3, 7}  // connecting edges
};

// Rotation angles
float rotX = 0, rotY = 0, rotZ = 0;

// Display parameters
const int centerX = 120; // Screen center X (240/2)
const int centerY = 67;  // Screen center Y (135/2)

// Color palette for rainbow effect
uint16_t rainbowColors[12] = {
    0xF800, 0xF400, 0xFC00, 0xFE00, // Red to Orange
    0xFF00, 0x87E0, 0x07E0, 0x07F0, // Yellow to Green
    0x001F, 0x481F, 0x781F, 0xF81F  // Blue to Magenta
};

// HTML page with Three.js 3D cube
const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html dir="rtl" lang="ar">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>مكعب ثلاثي الأبعاد - M5StickC Plus2</title>
    <style>
        body { 
            font-family: Arial, sans-serif; 
            margin: 0; 
            padding: 20px;
            background: linear-gradient(135deg, #1e3c72 0%, #2a5298 100%);
            color: white;
            min-height: 100vh;
            overflow-x: hidden;
        }
        .container { 
            max-width: 1200px; 
            margin: 0 auto; 
        }
        .info-panel {
            background: rgba(255,255,255,0.1);
            padding: 20px;
            border-radius: 15px;
            backdrop-filter: blur(10px);
            margin-bottom: 20px;
        }
        .canvas-container {
            background: rgba(0,0,0,0.3);
            border-radius: 15px;
            padding: 20px;
            margin: 20px 0;
        }
        .status {
            font-size: 18px;
            font-weight: bold;
            margin: 10px 0;
        }
        .rotation-data {
            display: flex;
            gap: 20px;
            flex-wrap: wrap;
            margin: 10px 0;
        }
        .axis-data {
            background: rgba(255,255,255,0.1);
            padding: 10px 15px;
            border-radius: 8px;
            min-width: 120px;
        }
        .axis-x { border-left: 4px solid #ff4444; }
        .axis-y { border-left: 4px solid #44ff44; }
        .axis-z { border-left: 4px solid #4444ff; }
        #webgl-output {
            width: 100%;
            height: 400px;
            border-radius: 10px;
        }
        .controls {
            text-align: center;
            margin: 20px 0;
        }
        .btn {
            background: #4CAF50;
            color: white;
            border: none;
            padding: 12px 24px;
            border-radius: 8px;
            cursor: pointer;
            font-size: 16px;
            margin: 5px;
        }
        .btn:hover { background: #45a049; }
        .btn-reset { background: #ff6b6b; }
        .btn-reset:hover { background: #ff5252; }
        .sensor-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(280px, 1fr));
            gap: 20px;
            margin: 15px 0;
        }
        .sensor-section {
            background: rgba(255,255,255,0.05);
            padding: 15px;
            border-radius: 10px;
            border: 1px solid rgba(255,255,255,0.1);
        }
        .sensor-section h3 {
            margin: 0 0 15px 0;
            color: #4ecdc4;
            font-size: 16px;
        }
        .sensor-data {
            display: flex;
            flex-direction: column;
            gap: 8px;
        }
        .sensor-item {
            display: flex;
            justify-content: space-between;
            align-items: center;
            padding: 8px 12px;
            background: rgba(255,255,255,0.05);
            border-radius: 6px;
            font-size: 14px;
        }
        .sensor-item strong {
            color: #ffffff;
        }
        .sensor-item span {
            color: #4ecdc4;
            font-weight: bold;
            font-family: monospace;
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="info-panel">
            <h1>🎮 مكعب ثلاثي الأبعاد تفاعلي</h1>
            <div class="status">معلومات الدوران المباشر من M5StickC Plus2</div>
            <div class="rotation-data">
                <div class="axis-data axis-x">
                    <strong>X-Axis (Roll)</strong><br>
                    <span id="rotX">0.0°</span>
                </div>
                <div class="axis-data axis-y">
                    <strong>Y-Axis (Pitch)</strong><br>
                    <span id="rotY">0.0°</span>
                </div>
                <div class="axis-data axis-z">
                    <strong>Z-Axis (Yaw)</strong><br>
                    <span id="rotZ">0.0°</span>
                </div>
            </div>
        </div>
        
        <!-- Sensor Data Panel -->
        <div class="info-panel">
            <h2>📊 بيانات الحساسات المباشرة</h2>
            <div class="sensor-grid">
                <div class="sensor-section">
                    <h3>🔄 مقياس التسارع (Accelerometer)</h3>
                    <div class="sensor-data">
                        <div class="sensor-item">
                            <strong>AX:</strong> <span id="accelX">0.00</span> g
                        </div>
                        <div class="sensor-item">
                            <strong>AY:</strong> <span id="accelY">0.00</span> g
                        </div>
                        <div class="sensor-item">
                            <strong>AZ:</strong> <span id="accelZ">0.00</span> g
                        </div>
                    </div>
                </div>
                
                <div class="sensor-section">
                    <h3>⚡ الجيروسكوب (Gyroscope)</h3>
                    <div class="sensor-data">
                        <div class="sensor-item">
                            <strong>GX:</strong> <span id="gyroX">0.00</span> °/s
                        </div>
                        <div class="sensor-item">
                            <strong>GY:</strong> <span id="gyroY">0.00</span> °/s
                        </div>
                        <div class="sensor-item">
                            <strong>GZ:</strong> <span id="gyroZ">0.00</span> °/s
                        </div>
                    </div>
                </div>
                
                <div class="sensor-section">
                    <h3>🧭 البوصلة المغناطيسية (Magnetometer)</h3>
                    <div class="sensor-data">
                        <div class="sensor-item">
                            <strong>MX:</strong> <span id="magX">0.00</span> μT
                        </div>
                        <div class="sensor-item">
                            <strong>MY:</strong> <span id="magY">0.00</span> μT
                        </div>
                        <div class="sensor-item">
                            <strong>MZ:</strong> <span id="magZ">0.00</span> μT
                        </div>
                    </div>
                </div>
            </div>
        </div>
        
        <div class="canvas-container">
            <div id="webgl-output"></div>
        </div>
        
        <div class="controls">
            <button class="btn btn-reset" onclick="resetRotation()">🔄 إعادة تعيين الدوران</button>
            <button class="btn" onclick="toggleAnimation()">⏯️ توقف/تشغيل</button>
        </div>
        
        <div class="info-panel">
            <div>📱 <strong>الجهاز:</strong> M5StickC Plus2</div>
            <div>🌐 <strong>الشبكة:</strong> <span id="networkName">---</span></div>
            <div id="lastUpdate">آخر تحديث: ---</div>
        </div>
    </div>

    <script src="https://cdnjs.cloudflare.com/ajax/libs/three.js/r128/three.min.js"></script>
    <script>
        let scene, camera, renderer, cube;
        let animationRunning = true;

        function initThreeJS() {
            // Create scene
            scene = new THREE.Scene();
            scene.background = new THREE.Color(0x1a1a2e);

            // Create camera
            camera = new THREE.PerspectiveCamera(75, 800/400, 0.1, 1000);
            camera.position.set(60, 60, 100); // Better position to see all faces
            camera.lookAt(0, 0, 0); // Look at the center of the cube

            // Create renderer
            renderer = new THREE.WebGLRenderer({ antialias: true });
            renderer.setSize(800, 400);
            renderer.shadowMap.enabled = true;
            renderer.shadowMap.type = THREE.PCFSoftShadowMap;
            document.getElementById('webgl-output').appendChild(renderer.domElement);

            // Create cube geometry
            const geometry = new THREE.BoxGeometry(40, 40, 40);
            
            // Function to create texture with text (creates new canvas for each texture)
            function createTextTexture(text, bgColor, textColor) {
                // Create a new canvas for each texture to avoid conflicts
                const canvas = document.createElement('canvas');
                const context = canvas.getContext('2d');
                canvas.width = 256;
                canvas.height = 256;
                
                // Clear the canvas and set background color
                context.fillStyle = bgColor;
                context.fillRect(0, 0, 256, 256);
                
                // Add border for better visibility
                context.strokeStyle = '#ffffff';
                context.lineWidth = 4;
                context.strokeRect(2, 2, 252, 252);
                
                // Draw text
                context.fillStyle = textColor;
                context.font = 'bold 80px Arial';  // Bigger font for better visibility
                context.textAlign = 'center';
                context.textBaseline = 'middle';
                context.fillText(text, 128, 128);
                
                // Create texture from canvas
                const texture = new THREE.CanvasTexture(canvas);
                texture.needsUpdate = true;
                return texture;
            }
            
            // Create materials for each face with different colors and numbers
            const materials = [
                new THREE.MeshPhongMaterial({map: createTextTexture('1', '#e74c3c', '#ffffff'), side: THREE.DoubleSide}), // Right - Red
                new THREE.MeshPhongMaterial({map: createTextTexture('2', '#27ae60', '#ffffff'), side: THREE.DoubleSide}), // Left - Green  
                new THREE.MeshPhongMaterial({map: createTextTexture('3', '#3498db', '#ffffff'), side: THREE.DoubleSide}), // Top - Blue
                new THREE.MeshPhongMaterial({map: createTextTexture('4', '#f39c12', '#000000'), side: THREE.DoubleSide}), // Bottom - Orange
                new THREE.MeshPhongMaterial({map: createTextTexture('5', '#9b59b6', '#ffffff'), side: THREE.DoubleSide}), // Front - Purple
                new THREE.MeshPhongMaterial({map: createTextTexture('6', '#e67e22', '#ffffff'), side: THREE.DoubleSide})  // Back - Dark Orange
            ];
            
            console.log('Created', materials.length, 'materials with textures'); // Debug log
            
            cube = new THREE.Mesh(geometry, materials);
            cube.castShadow = true;
            scene.add(cube);

            // Add wireframe
            const wireframeGeometry = new THREE.EdgesGeometry(geometry);
            const wireframeMaterial = new THREE.LineBasicMaterial({color: 0xffffff, linewidth: 2, transparent: true, opacity: 0.3});
            const wireframe = new THREE.LineSegments(wireframeGeometry, wireframeMaterial);
            cube.add(wireframe);

            // Add lights for better visibility
            const ambientLight = new THREE.AmbientLight(0x404040, 0.8); // Increased ambient light
            scene.add(ambientLight);

            const directionalLight = new THREE.DirectionalLight(0xffffff, 1.0); // Increased intensity
            directionalLight.position.set(50, 50, 50);
            directionalLight.castShadow = true;
            scene.add(directionalLight);

            // Add second directional light from opposite side
            const directionalLight2 = new THREE.DirectionalLight(0xffffff, 0.6);
            directionalLight2.position.set(-50, -50, -50);
            scene.add(directionalLight2);

            const pointLight = new THREE.PointLight(0xff6b6b, 0.3); // Reduced intensity
            pointLight.position.set(-50, -50, 50);
            scene.add(pointLight);
            
            // Add orbit controls for manual rotation (optional)
            // This allows user to manually rotate the cube to see all faces
            console.log('All 6 faces initialized with numbers 1-6');
        }

        function updateCube() {
            fetch('/sensors')
            .then(response => response.json())
            .then(data => {
                if (cube && animationRunning) {
                    // Convert degrees to radians and apply rotation
                    cube.rotation.x = data.rotX * Math.PI / 180;
                    cube.rotation.y = data.rotY * Math.PI / 180;
                    cube.rotation.z = data.rotZ * Math.PI / 180;
                }
                
                // Update rotation display
                document.getElementById('rotX').innerText = data.rotX.toFixed(1) + '°';
                document.getElementById('rotY').innerText = data.rotY.toFixed(1) + '°';
                document.getElementById('rotZ').innerText = data.rotZ.toFixed(1) + '°';
                
                // Update accelerometer data
                document.getElementById('accelX').innerText = data.accelX.toFixed(2);
                document.getElementById('accelY').innerText = data.accelY.toFixed(2);
                document.getElementById('accelZ').innerText = data.accelZ.toFixed(2);
                
                // Update gyroscope data
                document.getElementById('gyroX').innerText = data.gyroX.toFixed(2);
                document.getElementById('gyroY').innerText = data.gyroY.toFixed(2);
                document.getElementById('gyroZ').innerText = data.gyroZ.toFixed(2);
                
                // Update magnetometer data
                document.getElementById('magX').innerText = data.magX.toFixed(2);
                document.getElementById('magY').innerText = data.magY.toFixed(2);
                document.getElementById('magZ').innerText = data.magZ.toFixed(2);
                
                // Update network name
                if (data.networkName) {
                    document.getElementById('networkName').innerText = data.networkName;
                }
                
                document.getElementById('lastUpdate').innerText = `آخر تحديث: ${new Date().toLocaleString('ar')}`;
            })
            .catch(error => {
                console.error('خطأ في تحديث البيانات:', error);
            });
        }

        function animate() {
            requestAnimationFrame(animate);
            if (renderer && scene && camera) {
                renderer.render(scene, camera);
            }
        }

        function resetRotation() {
            fetch('/reset', { method: 'POST' })
            .then(() => {
                if (cube) {
                    cube.rotation.set(0, 0, 0);
                }
                console.log('تم إعادة تعيين الدوران');
            });
        }

        function toggleAnimation() {
            animationRunning = !animationRunning;
            console.log('الرسوم المتحركة:', animationRunning ? 'مُفعلة' : 'متوقفة');
        }

        // Initialize when page loads
        window.addEventListener('load', function() {
            initThreeJS();
            animate();
            updateCube();
            setInterval(updateCube, 100); // Update every 100ms
        });

        // Handle window resize
        window.addEventListener('resize', function() {
            if (camera && renderer) {
                camera.aspect = 800 / 400;
                camera.updateProjectionMatrix();
                renderer.setSize(800, 400);
            }
        });
    </script>
</body>
</html>
)rawliteral";

// Function prototypes
Point3D rotatePoint(Point3D point, float rx, float ry, float rz);
Point2D project3DTo2D(Point3D point3d);
void drawCube();
void drawAxis();
void displayInfo();
void handleRoot();
void handleSensors();
void handleReset();

Point3D rotatePoint(Point3D point, float rx, float ry, float rz) {
    Point3D rotated = point;
    
    // Rotate around X axis
    float cosX = cos(rx);
    float sinX = sin(rx);
    float tempY = rotated.y * cosX - rotated.z * sinX;
    float tempZ = rotated.y * sinX + rotated.z * cosX;
    rotated.y = tempY;
    rotated.z = tempZ;
    
    // Rotate around Y axis
    float cosY = cos(ry);
    float sinY = sin(ry);
    float tempX = rotated.x * cosY + rotated.z * sinY;
    tempZ = -rotated.x * sinY + rotated.z * cosY;
    rotated.x = tempX;
    rotated.z = tempZ;
    
    // Rotate around Z axis
    float cosZ = cos(rz);
    float sinZ = sin(rz);
    tempX = rotated.x * cosZ - rotated.y * sinZ;
    tempY = rotated.x * sinZ + rotated.y * cosZ;
    rotated.x = tempX;
    rotated.y = tempY;
    
    return rotated;
}

Point2D project3DTo2D(Point3D point3d) {
    Point2D point2d;
    // Simple perspective projection
    float perspective = 200.0 / (200.0 + point3d.z);
    point2d.x = centerX + (int)(point3d.x * perspective);
    point2d.y = centerY + (int)(point3d.y * perspective);
    return point2d;
}

void drawCube() {
    Point2D projectedVertices[8];
    
    // Project all vertices to 2D
    for (int i = 0; i < 8; i++) {
        Point3D rotated = rotatePoint(cubeVertices[i], rotX, rotY, rotZ);
        projectedVertices[i] = project3DTo2D(rotated);
    }
    
    // Draw all edges with rainbow colors
    for (int i = 0; i < 12; i++) {
        int vertex1 = cubeEdges[i][0];
        int vertex2 = cubeEdges[i][1];
        
        Point2D p1 = projectedVertices[vertex1];
        Point2D p2 = projectedVertices[vertex2];
        
        // Check if points are within screen bounds
        if (p1.x >= 0 && p1.x < 240 && p1.y >= 0 && p1.y < 135 &&
            p2.x >= 0 && p2.x < 240 && p2.y >= 0 && p2.y < 135) {
            M5.Display.drawLine(p1.x, p1.y, p2.x, p2.y, rainbowColors[i]);
        }
    }
    
    // Draw vertices as small circles
    for (int i = 0; i < 8; i++) {
        Point2D p = projectedVertices[i];
        if (p.x >= 0 && p.x < 240 && p.y >= 0 && p.y < 135) {
            M5.Display.fillCircle(p.x, p.y, 2, WHITE);
        }
    }
}


void drawAxis() {
    // Draw coordinate system at bottom left
    const int axisX = 20, axisY = 110;
    const int axisLength = 15;
    
    // X axis (Red)
    M5.Display.drawLine(axisX, axisY, axisX + axisLength, axisY, RED);
    M5.Display.drawString("X", axisX + axisLength + 2, axisY - 4);
    
    // Y axis (Green)
    M5.Display.drawLine(axisX, axisY, axisX, axisY - axisLength, GREEN);
    M5.Display.drawString("Y", axisX - 4, axisY - axisLength - 8);
    
    // Z axis (Blue) - diagonal to simulate 3D
    M5.Display.drawLine(axisX, axisY, axisX + axisLength/2, axisY - axisLength/2, BLUE);
    M5.Display.drawString("Z", axisX + axisLength/2 + 2, axisY - axisLength/2 - 4);
}

void displayInfo() {
    // Display rotation info at top with Z-axis status
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(WHITE, BLACK);
    M5.Display.setCursor(5, 5);
    M5.Display.printf("RX:%.1f RY:%.1f RZ:%.1f", 
                      rotX * 180 / PI, rotY * 180 / PI, rotZ * 180 / PI);
    
    // Z-axis active indicator
    M5.Display.setCursor(180, 5);
    M5.Display.setTextColor(GREEN, BLACK);
    M5.Display.print("MAG-ON");
    
    // Display accelerometer and gyroscope data (for debugging sensors)
    auto data = M5.Imu.getImuData();
    M5.Display.setCursor(5, 15);
    M5.Display.setTextColor(CYAN, BLACK);
    M5.Display.printf("AX:%.2f AY:%.2f AZ:%.2f", data.accel.x, data.accel.y, data.accel.z);
    
    M5.Display.setCursor(5, 25);
    M5.Display.setTextColor(YELLOW, BLACK);
    M5.Display.printf("GX:%.2f GY:%.2f GZ:%.2f", data.gyro.x, data.gyro.y, data.gyro.z);
    
    // Display magnetometer data with status indicator
    M5.Display.setCursor(5, 35);
    M5.Display.setTextColor(MAGENTA, BLACK);
    M5.Display.printf("MX:%.1f MY:%.1f MZ:%.1f", data.mag.x, data.mag.y, data.mag.z);
    
    // Display magnetometer status with detailed info
    M5.Display.setCursor(180, 35);
    float magStrength = sqrt(data.mag.x * data.mag.x + data.mag.y * data.mag.y + data.mag.z * data.mag.z);
    if (magStrength > 10.0) {
        M5.Display.setTextColor(GREEN, BLACK);
        M5.Display.printf("OK");
    } else if (magStrength > 5.0) {
        M5.Display.setTextColor(YELLOW, BLACK);
        M5.Display.printf("LOW");
    } else {
        M5.Display.setTextColor(RED, BLACK);
        M5.Display.printf("WEAK");
    }
    
    // Display Z rotation status
    M5.Display.setCursor(5, 45);
    M5.Display.setTextColor(ORANGE, BLACK);
    M5.Display.printf("Z-Status: %.1f deg", rotZ * 180 / PI);
    
    // Display WiFi status
    M5.Display.setCursor(5, 125);
    if (WiFi.status() == WL_CONNECTED) {
        M5.Display.setTextColor(GREEN, BLACK);
        M5.Display.printf("Web: %s", WiFi.localIP().toString().c_str());
    } else {
        M5.Display.setTextColor(RED, BLACK);
        M5.Display.println("No WiFi");
    }
}

void handleRoot() {
    server.send(200, "text/html", htmlPage);
}

void handleSensors() {
    auto data = M5.Imu.getImuData();
    
    String json = "{";
    // Rotation data
    json += "\"rotX\":" + String(rotX * 180 / PI, 1) + ",";
    json += "\"rotY\":" + String(rotY * 180 / PI, 1) + ",";
    json += "\"rotZ\":" + String(rotZ * 180 / PI, 1) + ",";
    
    // Accelerometer data
    json += "\"accelX\":" + String(data.accel.x, 2) + ",";
    json += "\"accelY\":" + String(data.accel.y, 2) + ",";
    json += "\"accelZ\":" + String(data.accel.z, 2) + ",";
    
    // Gyroscope data  
    json += "\"gyroX\":" + String(data.gyro.x, 2) + ",";
    json += "\"gyroY\":" + String(data.gyro.y, 2) + ",";
    json += "\"gyroZ\":" + String(data.gyro.z, 2) + ",";
    
    // Magnetometer data
    json += "\"magX\":" + String(data.mag.x, 2) + ",";
    json += "\"magY\":" + String(data.mag.y, 2) + ",";
    json += "\"magZ\":" + String(data.mag.z, 2) + ",";
    
    // Network information
    json += "\"networkName\":\"" + String(ssid) + "\"";
    
    json += "}";
    
    server.send(200, "application/json", json);
}

void handleReset() {
    rotX = rotY = rotZ = 0;
    server.send(200, "text/plain", "Reset successful");
}

void setup() {
    M5.begin();
    
    // Critical: Hold power on for M5StickC Plus2
    pinMode(HOLD_PIN, OUTPUT);
    digitalWrite(HOLD_PIN, HIGH);
    
    // Display setup
    M5.Display.setRotation(1);
    M5.Display.fillScreen(BLACK);
    M5.Display.setTextColor(WHITE, BLACK);
    M5.Display.setTextSize(1);
    
    Serial.begin(115200);
    Serial.println("M5StickC Plus2 3D Cube with Web Interface Starting...");
    
    // Initialize IMU
    if (!M5.Imu.begin()) {
        Serial.println("IMU initialization failed!");
        M5.Display.setCursor(10, 50);
        M5.Display.setTextColor(RED, BLACK);
        M5.Display.println("IMU Error!");
        while(1) delay(1000);
    }
    
    Serial.println("IMU initialized successfully");
    
    // Display startup message
    M5.Display.setCursor(40, 40);
    M5.Display.setTextColor(GREEN, BLACK);
    M5.Display.println("3D Cube + Web");
    M5.Display.setCursor(60, 55);
    M5.Display.println("Starting WiFi...");
    
    // Connect to WiFi
    WiFi.begin(ssid, password);
    M5.Display.setCursor(40, 70);
    M5.Display.println(String(ssid));
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(1000);
        Serial.print(".");
        M5.Display.setCursor(5 + (attempts % 20) * 8, 85);
        M5.Display.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWiFi connected!");
        Serial.print("IP address: ");
        Serial.println(WiFi.localIP());
        
        M5.Display.fillScreen(BLACK);
        M5.Display.setCursor(30, 30);
        M5.Display.setTextColor(GREEN, BLACK);
        M5.Display.println("WiFi Connected!");
        M5.Display.setCursor(20, 45);
        M5.Display.setTextColor(CYAN, BLACK);
        M5.Display.println("IP: " + WiFi.localIP().toString());
        M5.Display.setCursor(25, 60);
        M5.Display.setTextColor(YELLOW, BLACK);
        M5.Display.println("Web Interface Ready");
        
        // Setup web server
        server.on("/", handleRoot);
        server.on("/sensors", handleSensors);
        server.on("/reset", HTTP_POST, handleReset);
        server.begin();
        
        Serial.println("Web Server started");
        Serial.println("Access: http://" + WiFi.localIP().toString());
    } else {
        M5.Display.fillScreen(BLACK);
        M5.Display.setCursor(30, 40);
        M5.Display.setTextColor(RED, BLACK);
        M5.Display.println("WiFi Failed!");
        Serial.println("WiFi connection failed!");
    }
    
    delay(3000);
}

void loop() {
    M5.update();
    
    // Handle web server requests
    server.handleClient();
    
    // Read IMU data
    auto imu_update = M5.Imu.update();
    if (imu_update) {
        auto data = M5.Imu.getImuData();
        
        // Calculate rotation angles from accelerometer data (tilt sensing)
        // Accelerometer measures gravity direction, allowing us to determine device orientation
        
        // Add dead zone to ignore small movements and noise
        float deadZone = 0.1;  // Ignore movements smaller than this
        float sensitivity = 1.0;  // Sensitivity multiplier
        
        // Apply dead zone filter to accelerometer data
        float accelX = (abs(data.accel.x) > deadZone) ? data.accel.x : 0;
        float accelY = (abs(data.accel.y) > deadZone) ? data.accel.y : 0;
        float accelZ = (abs(data.accel.z) > deadZone) ? data.accel.z : 0;
        
        // Calculate tilt angles from accelerometer data
        // Roll (rotation around X axis) - side to side tilt
        rotX = atan2(accelY, sqrt(accelX * accelX + accelZ * accelZ)) * sensitivity;
        
        // Pitch (rotation around Y axis) - forward/backward tilt  
        rotY = atan2(-accelX, sqrt(accelY * accelY + accelZ * accelZ)) * sensitivity;
        
        // Yaw (rotation around Z axis) - using magnetometer (compass)
        // Apply dead zone filter to magnetometer data to reduce noise
        float magX = (abs(data.mag.x) > 5.0) ? data.mag.x : 0; // 5μT dead zone (reduced sensitivity)
        float magY = (abs(data.mag.y) > 5.0) ? data.mag.y : 0; // 5μT dead zone (reduced sensitivity)
        
        // Calculate Yaw angle from magnetometer data
        if (magX != 0 || magY != 0) {
            rotZ = atan2(magY, magX) * sensitivity;
            
            // Normalize angle to -PI to +PI range
            if (rotZ > PI) rotZ -= 2 * PI;
            if (rotZ < -PI) rotZ += 2 * PI;
        } else {
            // If magnetometer is too weak, try using raw values with lower threshold
            if (abs(data.mag.x) > 1.0 || abs(data.mag.y) > 1.0) {
                rotZ = atan2(data.mag.y, data.mag.x) * sensitivity;
                if (rotZ > PI) rotZ -= 2 * PI;
                if (rotZ < -PI) rotZ += 2 * PI;
            }
            // Otherwise keep previous rotZ value
        }
        
        // Optional: Apply smoothing filter to reduce jitter on all axes
        static float prevRotX = 0, prevRotY = 0, prevRotZ = 0;
        float alpha = 0.8; // Smoothing factor for X and Y (0.0 = no smoothing, 1.0 = maximum smoothing)
        float alphaZ = 0.6; // Less smoothing for Z axis to be more responsive
        
        rotX = alpha * prevRotX + (1 - alpha) * rotX;
        rotY = alpha * prevRotY + (1 - alpha) * rotY;
        rotZ = alphaZ * prevRotZ + (1 - alphaZ) * rotZ; // More responsive Z
        
        prevRotX = rotX;
        prevRotY = rotY;
        prevRotZ = rotZ;
    }
    
    // Button controls
    if (M5.BtnA.wasPressed()) {
        // Reset rotation
        rotX = rotY = rotZ = 0;
        Serial.println("Rotation reset");
    }
    
    // Clear screen with fade effect for smooth animation
    M5.Display.fillScreen(BLACK);
    
    // Draw 3D cube
    drawCube();
    
    // Draw coordinate system
    drawAxis();
    
    // Display rotation information and WiFi status
    displayInfo();
    
    // Frame rate control
    delay(50);
}