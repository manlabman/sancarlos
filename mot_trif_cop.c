#include <XC164.h> // Incluye el header específico de tu entorno
#include "i2c.h"   // Supón que tienes una librería I2C para el XC164

#define PWM_PERIOD 1000 // Período para la señal PWM
#define EEPROM_ADDR 0x50 // Dirección del 24FC128 en el bus I2C

// Función para inicializar PWM para 3 fases
void PWM_Init(void) {
    // Configura los registros de PWM del XC164 (ejemplo, consulta tu manual)
    PW0_PER = PWM_PERIOD; // Fase U
    PW1_PER = PWM_PERIOD; // Fase V
    PW2_PER = PWM_PERIOD; // Fase W
    // Habilita las salidas
    PW0_CON = 0x8001;
    PW1_CON = 0x8001;
    PW2_CON = 0x8001;
}

// Función para leer velocidad deseada de la EEPROM
unsigned int Read_Speed_From_EEPROM(void) {
    unsigned char data[2];
    I2C_Read(EEPROM_ADDR, 0x00, data, 2); // Lee 2 bytes desde dirección 0x00
    return (data[0] << 8) | data[1]; // Convierte a entero
}

// Función para controlar el motor
void Motor_Control(unsigned int speed) {
    // Ajusta el duty cycle de las 3 fases
    PW0_DUTY = speed; // Fase U
    PW1_DUTY = speed; // Fase V
    PW2_DUTY = speed; // Fase W
}

int main(void) {
    PWM_Init();
    I2C_Init(); // Inicializa el I2C del XC164

    while(1) {
        unsigned int speed = Read_Speed_From_EEPROM(); // Lee velocidad deseada
        Motor_Control(speed); // Aplica velocidad al motor
        // Aquí puedes agregar lógica para cambiar fases, sentido de giro, etc.
    }
}
