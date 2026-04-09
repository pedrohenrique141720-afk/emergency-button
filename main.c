#include <stdio.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define BOTAO GPIO_NUM_4
#define LED GPIO_NUM_2
#define BUZZER GPIO_NUM_32
#define CENTRAL GPIO_NUM_18

void ponto() {
    gpio_set_level(CENTRAL, 1);
    vTaskDelay(pdMS_TO_TICKS(200));
    gpio_set_level(CENTRAL, 0);
    vTaskDelay(pdMS_TO_TICKS(200));
}

void traco() {
    gpio_set_level(CENTRAL, 1);
    vTaskDelay(pdMS_TO_TICKS(600));
    gpio_set_level(CENTRAL, 0);
    vTaskDelay(pdMS_TO_TICKS(200));
}

void enviar_SOS() {
    // S (...)
    ponto(); ponto(); ponto();

    vTaskDelay(pdMS_TO_TICKS(400));

    // O (---)
    traco(); traco(); traco();

    vTaskDelay(pdMS_TO_TICKS(400));

    // S (...)
    ponto(); ponto(); ponto();
}

void alerta() {
    for(int i=0;i<10;i++){
        gpio_set_level(LED,1);
        gpio_set_level(BUZZER,1);
        vTaskDelay(pdMS_TO_TICKS(300));

        gpio_set_level(LED,0);
        gpio_set_level(BUZZER,0);
        vTaskDelay(pdMS_TO_TICKS(300));
    }
}

void app_main() {

    gpio_set_direction(BOTAO, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BOTAO, GPIO_PULLUP_ONLY);

    gpio_set_direction(LED, GPIO_MODE_OUTPUT);
    gpio_set_direction(BUZZER, GPIO_MODE_OUTPUT);
    gpio_set_level(BUZZER,0);
    gpio_set_direction(CENTRAL, GPIO_MODE_OUTPUT);

    int tempo = 0;

    while (1) {

        if(gpio_get_level(BOTAO) == 0) {
            tempo++;
             printf("%d\n", tempo);
            vTaskDelay(pdMS_TO_TICKS(1000));
         
            if(tempo >= 10){
                alerta();
                enviar_SOS();
                tempo = 0;
            }
        }
        else{
            tempo = 0;
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}