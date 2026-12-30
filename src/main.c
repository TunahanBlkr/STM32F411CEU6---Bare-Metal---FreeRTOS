#include "UGV.h"

#define MCP4725_TEST
#define MESSAGE_BUFFER_SIZE 128

static void vInit_Task(void *pvParameters);

int main() {

    if (xTaskCreate(vInit_Task, "Init_Task", 512, NULL, 3, NULL) != pdPASS) {
        return -1;
    }

    vTaskStartScheduler();

    while (1) {}

    return 0;
}

int8_t Initializer(void) {
    if(IMU_Initialize() != 0)   return -1;
    if(GPS_Initialize() != 0)   return -1;
    if(Motor_Initialize() != 0) return -1;
    
    return 0;
}

void vBlinkPC13(void *pvParameters) {
    (void)pvParameters;

    while(1) {
        GPIOC->BSRR = GPIO_BSRR_BS13_Msk; //PC13 Set, LED OFF
        vTaskDelay(pdMS_TO_TICKS(500));
        GPIOC->BSRR = GPIO_BSRR_BR13_Msk; //PC13 Clear, LED ON
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vMCP4725_Test(void *pvParameters) {
    (void)pvParameters;

    char complete_message[MESSAGE_BUFFER_SIZE] = "Basarili\r\n";
    char berr_err_message[MESSAGE_BUFFER_SIZE] = "berrError\r\n";
    char arlo_err_message[MESSAGE_BUFFER_SIZE] = "arloError\r\n";
    char af_err_message[MESSAGE_BUFFER_SIZE]   = "afError\r\n";

    uint8_t addr;
    uint8_t inc = 0;
    bool address_found = false;

    while(1) {
        if(!address_found) {
            addr = 0x60 + inc;
            inc = (inc + 1) % 4;
        }
        I2C_Status_t status = MCP4725_setVoltage(addr, 3072, MCP4725_DAC_W);

        if(status == COMPLETED) {
            USART2_Write((uint8_t*) complete_message, 10);
            address_found = true;
        } else if(status == BERR_ERR) {
            USART2_Write((uint8_t*) berr_err_message, 11);
        } else if(status == ARLO_ERR) {
            USART2_Write((uint8_t*) arlo_err_message, 11);
        } else if(status == AF_ERR) {
            USART2_Write((uint8_t*) af_err_message, 9);
        }

        vTaskDelay(pdMS_TO_TICKS(2500));
    }
}

static void vInit_Task(void *pvParameters) {
    (void)pvParameters;

#ifdef MCP4725_TEST
    xTaskCreate( vBlinkPC13, "BlinkPC13", 512, NULL, 2, NULL );
    xTaskCreate( vMCP4725_Test, "MCP4725_Test", 512, NULL, 2, NULL );
#else
    if (Initializer() != 0) {
        xTaskCreate( vBlinkPC13, "BlinkPC13", 512, NULL, 2, NULL );
    } else {
        xTaskCreate( vIMU_Task, "IMU_Task", 512, NULL, 2, NULL );
        xTaskCreate( vGPS_Task, "GPS_Task", 512, NULL, 2, NULL );
        xTaskCreate( vMotor_Controller_Task, "Motor_Controller_Task", 512, NULL, 2, NULL );
    }
#endif

    vTaskDelete(NULL);
}