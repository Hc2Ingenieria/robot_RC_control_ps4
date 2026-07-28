/*
 * =====================================================================================
 * PROYECTO: Utilidad de Limpieza de Memoria NVS y Desvinculación de Controles PS4
 * ENTIDAD: Fundación HC2B: Tecnología con impacto social
 * SOPORTE TÉCNICO: +57 3188958645
 * 
 * DESCRIPCIÓN GENERAL:
 * Firmware de mantenimiento para la tarjeta ESP32 encargado de resetear las tablas de
 * vinculación Bluetooth (Bonded Devices) almacenadas en la memoria No Volátil (NVS).
 * 
 * PROCESO TÉCNICO:
 * Al inicializar el stack con 'PS4.begin()', la herramienta consulta el registro de
 * dispositivos emparejados mediante 'esp_bt_gap_get_bond_device_list' y ejecuta un 
 * borrado iterativo con 'esp_bt_gap_remove_bond_device'.
 * 
 * APLICACIÓN PRÁCTICA:
 * Este script debe ejecutarse previamente cuando se requiera enlazar un nuevo mando 
 * de PS4 a la ESP32. Al eliminar la dirección MAC previamente asociada, se liberan 
 * las claves de enlace en la pila de Bluedroid, permitiendo que la placa acepte 
 * conexiones de un nuevo control sin bloqueos por emparejamiento previo.
 * =====================================================================================
 */

#include <PS4Controller.h>
#include "esp_bt_main.h"
#include "esp_bt_device.h"
#include "esp_gap_bt_api.h"
#include "esp_err.h"

void setup() 
{
  PS4.begin();  
  uint8_t pairedDeviceBtAddr[20][6];  
  int count = esp_bt_gap_get_bond_device_num();
  esp_bt_gap_get_bond_device_list(&count, pairedDeviceBtAddr);
  for(int i = 0; i < count; i++) 
  {
    esp_bt_gap_remove_bond_device(pairedDeviceBtAddr[i]);
  }
}
 
void loop() 
{
}
