#pragma once
// Configuración propia de este juego (el resto de source/ es común a los ports iOS; maestra: Asphalt-Audi-RS3-iOS-vita).
#define PORT_NAME "Block Breaker Deluxe 2"
#define PORT_SLUG "bbdeluxe2"
#define PORT_EXEC "BBD2"                // CFBundleExecutable
#define PORT_ROTATION 0                // vertical (como Block Breaker 3); Info.plist sin orientación
#define PORT_2D 1                      // juego 2D: el menú ofrece el filtro "pixel"
#define PORT_STRETCH 0
#define PORT_SYSTEM_VERSION "3.1.3"    // MinimumOSVersion 2.2.1
#define PORT_DEVICE_MACHINE "iPhone2,1"
#define GLES_POOL_MB 16
#define PORT_ACCEL_FROM_STICK 1        // UIAccelerometer importado: stick izquierdo = inclinación
#define PORT_SCREEN_W 320
#define PORT_SCREEN_H 480
#define PORT_SCREEN_SCALE 1.0f
#define PORT_GL_DIAG 0                 // sin capturas TGA ni trazado de frame en disco (mejor rendimiento)
