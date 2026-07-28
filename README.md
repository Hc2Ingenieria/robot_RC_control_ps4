# 🎮 Control de Robot RC (Tracción Tanque / Proporcional) con Mando PS4 (ESP32)

Firmware para la tarjeta **ESP32** que permite el control inalámbrico en tiempo real de un chasis robótico diferencial mediante un mando de **PlayStation 4** vía Bluetooth Clásico.

---

## 📋 Información del Proyecto
* **Entidad:** Fundación HC2B
* **Soporte Técnico:** +57 3188958645
* **Target Hardware:** ESP32 (DevKit v1 / Node32S)

---

## ⚙️ Requisitos de Compilación y Configuración

Para garantizar la correcta compilación y compatibilidad con la API de control de motores y Bluetooth, configura el IDE de Arduino con los siguientes parámetros:

* **Core de ESP32:** Versión **2.0.11** (o cualquier versión de la rama `2.x`).
* **Librería Requerida:** `PS4Controller` (v1.1.0).

> ⚠️ **Nota Importante sobre la v2.x:** Este código utiliza la sintaxis clásica de la API LEDC (`ledcSetup` y `ledcAttachPin`).

---

## ⚠️ LIMPIEZA DE MEMORIA FLASH (Cambio de Control / Dirección MAC)

El stack de Bluetooth Bluedroid en la ESP32 almacena las tablas de emparejamiento (Bonded Devices) en la memoria No Volátil (NVS). 

**En caso de cambiar la dirección MAC del control de PS4 o vincular un mando diferente, es estrictamente necesario ejecutar previamente el script `Remover_dispositivos_RC_emparejados.ino` en la ESP32.**

### Proceso para cambiar de mando:
1. Sube y ejecuta el sketch **`Remover_dispositivos_RC_emparejados.ino`** en la ESP32 para limpiar los registros de emparejamiento antiguos almacenados en la Flash.
2. Registra la nueva dirección MAC en el control de PS4 usando herramientas como *SixaxisPairTool* o *ESP32-PS4-Mac-Changer*.
3. Actualiza la MAC en la línea `PS4.begin("XX:XX:XX:XX:XX:XX")` del código principal.
4. Sube el código del robot y procede a vincular el nuevo control.

---

## 📌 Asignación de Pines (Pinout)

### Pines de Dirección (Puente H)
| Función | Variable | Pin GPIO ESP32 | Descripción |
| :--- | :---: | :---: | :--- |
| **MIA** | `mia` | GPIO 26 | Motor Izquierdo (Avance) |
| **MIR** | `mir` | GPIO 27 | Motor Izquierdo (Reversa) |
| **MDA** | `mda` | GPIO 12 | Motor Derecho (Avance) |
| **MDR** | `mdr` | GPIO 14 | Motor Derecho (Reversa) |

### Pines de Control PWM (Velocidad)
| Variable | Pin GPIO ESP32 | Canal LEDC | Frecuencia | Resolución |
| :---: | :---: | :---: | :---: | :---: |
| Motor Izquierdo | GPIO 25 | **Canal 0** (`ch0`) | 5000 Hz | 8 bits (0-255) |
| Motor Derecho | GPIO 13 | **Canal 1** (`ch1`) | 5000 Hz | 8 bits (0-255) |

---

## 🕹️ Modos de Control

1. **Control Proporcional (Modo Tanque):**
   * **`LStickY`**: Controla el sentido y la velocidad del motor izquierdo.
   * **`RStickY`**: Controla el sentido y la velocidad del motor derecho.
   * Cuenta con una zona muerta (-5 a 5) para evitar movimiento en reposo.

2. **Control Digital (D-Pad / Cruceta):**
   * **`Up` / `Down`**: Avance y reversa directos.
   * **`Left` / `Right`**: Giros sobre el propio eje.

3. **Modificador de Velocidad (Turbo con R1):**
   * **R1 Suelto (`R1 == 0`):** Limita la potencia a velocidad de precisión (130 / 255).
   * **R1 Presionado (`R1 == 1`):** Habilita la potencia máxima / turbo (255 / 255).
