/*
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_log.h"

// --- Pin Definitions ---
// Sensor Pins (D1 to D8)
const int SENSOR_PINS[] = {1, 2, 5, 4, 8, 3, 46, 9}; 
const int SENSOR_WEIGHTS[] = {-40, -30, -20, -10, 10, 20, 30, 40};

// Motor Pins (L298N)
#define ENA_RIGHT_PWM  47   // Speed Control Right
#define ENB_LEFT_PWM   11  // Speed Control Left
#define IN1_RIGHT      48  // Direction Right
#define IN2_RIGHT      45
#define IN3_LEFT       12  // Direction Left
#define IN4_LEFT       13

// --- PID Constants ---
float Kp = 4.5; 
float Kd = 1.2;
float Ki = 0.0;

// --- Speed Settings ---
#define BASE_SPEED 160     // 0-255 range
#define MAX_SPEED  250

static const char *TAG = "ROBOT_CONTROL";

void init_peripherals() {
    // 1. Configure Motor Direction Pins
    gpio_config_t motor_io_conf = {
        .pin_bit_mask = (1ULL<<IN1_RIGHT) | (1ULL<<IN2_RIGHT) | (1ULL<<IN3_LEFT) | (1ULL<<IN4_LEFT),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = 0, .pull_down_en = 0, .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&motor_io_conf);

    // 2. Configure Sensor Pins as Inputs
    uint64_t sensor_mask = 0;
    for(int i=0; i<8; i++) sensor_mask |= (1ULL << SENSOR_PINS[i]);
    gpio_config_t sensor_io_conf = {
        .pin_bit_mask = sensor_mask,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = 1, // Assume Active Low sensors
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&sensor_io_conf);

    // 3. Configure LEDC PWM for Speed Control
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_8_BIT,
        .freq_hz = 5000,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&ledc_timer);

    ledc_channel_config_t chan_right = {
        .speed_mode = LEDC_LOW_SPEED_MODE, .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0, .intr_type = LEDC_INTR_DISABLE,
        .gpio_num = ENA_RIGHT_PWM, .duty = 0, .hpoint = 0
    };
    ledc_channel_config(&chan_right);

    ledc_channel_config_t chan_left = {
        .speed_mode = LEDC_LOW_SPEED_MODE, .channel = LEDC_CHANNEL_1,
        .timer_sel = LEDC_TIMER_0, .intr_type = LEDC_INTR_DISABLE,
        .gpio_num = ENB_LEFT_PWM, .duty = 0, .hpoint = 0
    };
    ledc_channel_config(&chan_left);
}

void set_motors(int left_speed, int right_speed) {
    // Right Motor Forward
    gpio_set_level(IN1_RIGHT, 1); gpio_set_level(IN2_RIGHT, 0);
    // Left Motor Forward
    gpio_set_level(IN3_LEFT, 1); gpio_set_level(IN4_LEFT, 0);

    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, right_speed);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, left_speed);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1);
}

void app_main(void) {
    init_peripherals();
    
    int last_error = 0;
    
    while(1) {
        int current_error = 0;
        int active_sensors = 0;

        // Calculate Weighted Error
        for(int i=0; i<8; i++) {
            if(gpio_get_level(SENSOR_PINS[i]) == 0) { // Assuming 0 = Line detected
                current_error += SENSOR_WEIGHTS[i];
                active_sensors++;
            }
        }

        // If no sensors see the line, use the last known error to stay on track
        if (active_sensors > 0) {
            current_error /= active_sensors;
        } else {
            current_error = (last_error > 0) ? 40 : -40; 
        }

        // PID Calculation
        int P = current_error;
        int D = current_error - last_error;
        int correction = (Kp * P) + (Kd * D);
        last_error = current_error;

        int left_speed = BASE_SPEED + correction;
        int right_speed = BASE_SPEED - correction;

        // Constrain speeds
        if(left_speed > MAX_SPEED) left_speed = MAX_SPEED;
        if(left_speed < 0) left_speed = 0;
        if(right_speed > MAX_SPEED) right_speed = MAX_SPEED;
        if(right_speed < 0) right_speed = 0;

        set_motors(left_speed, right_speed);

        vTaskDelay(pdMS_TO_TICKS(10)); // 100Hz Loop
    }
}
*/

/*
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"

// Use the same Pin Definitions and init_peripherals() from the previous code
// --- Pin Definitions ---
// Sensor Pins (D1 to D8)
const int SENSOR_PINS[] = {1, 2, 5, 4, 8, 3, 46, 9}; 
const int SENSOR_WEIGHTS[] = {-40, -30, -20, -10, 10, 20, 30, 40};

// Motor Pins (L298N)
#define ENA_RIGHT_PWM  47   // Speed Control Right
#define ENB_LEFT_PWM   11  // Speed Control Left
#define IN1_RIGHT      48  // Direction Right
#define IN2_RIGHT      45
#define IN3_LEFT       12  // Direction Left
#define IN4_LEFT       13

// --- PID Constants ---
float Kp = 4.5; 
float Kd = 1.2;
float Ki = 0.0;

// --- Speed Settings ---
#define BASE_SPEED 160     // 0-255 range
#define MAX_SPEED  250

static const char *TAG = "ROBOT_CONTROL";

void init_peripherals() {
    // 1. Configure Motor Direction Pins
    gpio_config_t motor_io_conf = {
        .pin_bit_mask = (1ULL<<IN1_RIGHT) | (1ULL<<IN2_RIGHT) | (1ULL<<IN3_LEFT) | (1ULL<<IN4_LEFT),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = 0, .pull_down_en = 0, .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&motor_io_conf);

    // 2. Configure Sensor Pins as Inputs
    uint64_t sensor_mask = 0;
    for(int i=0; i<8; i++) sensor_mask |= (1ULL << SENSOR_PINS[i]);
    gpio_config_t sensor_io_conf = {
        .pin_bit_mask = sensor_mask,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = 1, // Assume Active Low sensors
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&sensor_io_conf);

    // 3. Configure LEDC PWM for Speed Control
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .duty_resolution = LEDC_TIMER_8_BIT,
        .freq_hz = 5000,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&ledc_timer);

    ledc_channel_config_t chan_right = {
        .speed_mode = LEDC_LOW_SPEED_MODE, .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0, .intr_type = LEDC_INTR_DISABLE,
        .gpio_num = ENA_RIGHT_PWM, .duty = 0, .hpoint = 0
    };
    ledc_channel_config(&chan_right);

    ledc_channel_config_t chan_left = {
        .speed_mode = LEDC_LOW_SPEED_MODE, .channel = LEDC_CHANNEL_1,
        .timer_sel = LEDC_TIMER_0, .intr_type = LEDC_INTR_DISABLE,
        .gpio_num = ENB_LEFT_PWM, .duty = 0, .hpoint = 0
    };
    ledc_channel_config(&chan_left);
}


void move_straight(int speed, int duration_ms) {
    // Right Forward
    gpio_set_level(IN1_RIGHT, 1); gpio_set_level(IN2_RIGHT, 0);
    // Left Forward
    gpio_set_level(IN3_LEFT, 1);  gpio_set_level(IN4_LEFT, 0);
    
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, speed); // Right
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, speed); // Left
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1);
    
    vTaskDelay(pdMS_TO_TICKS(duration_ms));
}

void turn_right(int speed, int duration_ms) {
    // Right Backward, Left Forward (Point Turn)
    gpio_set_level(IN1_RIGHT, 0); gpio_set_level(IN2_RIGHT, 1);
    gpio_set_level(IN3_LEFT, 1);  gpio_set_level(IN4_LEFT, 0);
    
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, speed);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, speed);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1);
    
    vTaskDelay(pdMS_TO_TICKS(duration_ms));
}

void turn_left(int speed, int duration_ms) {
    // Right Forward, Left Backward (Point Turn)
    gpio_set_level(IN1_RIGHT, 1); gpio_set_level(IN2_RIGHT, 0);
    gpio_set_level(IN3_LEFT, 0);  gpio_set_level(IN4_LEFT, 1);
    
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, speed);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, speed);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1);
    
    vTaskDelay(pdMS_TO_TICKS(duration_ms));
}

void stop_motors() {
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 0);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1);
}

void app_main(void) {
    init_peripherals();
    
    // Give yourself 3 seconds to put the bot down after turning it on
    vTaskDelay(pdMS_TO_TICKS(3000));

    // 1. Go straight for 3 meters (~7.5 seconds)
    move_straight(200, 7500);

    // 2. Take a Right Turn (Adjust 500ms based on your floor)
    turn_right(180, 500);

    // 3. Go straight for 2 meters (~5 seconds)
    move_straight(200, 5000);

    // 4. Take a Left Turn
    turn_left(180, 500);

    // 5. Stop
    //stop_motors();
}
    */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h" // Required for task communication
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_log.h"

// --- Pin Definitions ---
const int SENSOR_PINS[] = {7, 15, 16, 17, 18, 12, 13, 14}; 
const int SENSOR_WEIGHTS[] = {-40, -30, -20, -10, 10, 20, 30, 40};

#define ENA_RIGHT_PWM  8   
#define ENB_LEFT_PWM   9   
#define IN1_RIGHT      10  
#define IN2_RIGHT      11
#define IN3_LEFT       21  
#define IN4_LEFT       47

#define BASE_SPEED 160
#define MAX_SPEED  250

// --- Global Handles ---
QueueHandle_t sensor_queue; // The "Mailbox" for Error values

// Function to set motor speeds (used by the Motor Task)
void set_motors(int left_speed, int right_speed) {
    gpio_set_level(IN1_RIGHT, 1); gpio_set_level(IN2_RIGHT, 0);
    gpio_set_level(IN3_LEFT, 1);  gpio_set_level(IN4_LEFT, 0);

    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, right_speed);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1, left_speed);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_1);
}

// --- TASK 1: Sensor Data Acquisition ---
void sensor_task(void *pvParameters) {
    int last_valid_error = 0;

    while (1) {
        int current_error = 0;
        int active_sensors = 0;

        for (int i = 0; i < 8; i++) {
            if (gpio_get_level(SENSOR_PINS[i]) == 0) { 
                current_error += SENSOR_WEIGHTS[i];
                active_sensors++;
            }
        }

        if (active_sensors > 0) {
            current_error /= active_sensors;
            last_valid_error = current_error;
        } else {
            // If line lost, send the extreme last known error
            current_error = (last_valid_error > 0) ? 40 : -40;
        }

        // Send the error to the queue (don't block if queue is full)
        xQueueOverwrite(sensor_queue, &current_error);

        vTaskDelay(pdMS_TO_TICKS(10)); // Sample every 10ms
    }
}

// --- TASK 2: Motor Control & PID ---
void motor_task(void *pvParameters) {
    int error = 0;
    int last_error = 0;
    float Kp = 4.5, Kd = 1.2;

    while (1) {
        // Wait for a new error value from the sensor task
        // portMAX_DELAY means wait forever until data arrives
        if (xQueueReceive(sensor_queue, &error, portMAX_DELAY)) {
            
            // PID Calculation
            int P = error;
            int D = error - last_error;
            int correction = (Kp * P) + (Kd * D);
            last_error = error;

            int left_speed = BASE_SPEED + correction;
            int right_speed = BASE_SPEED - correction;

            // Constrain
            left_speed = (left_speed > MAX_SPEED) ? MAX_SPEED : (left_speed < 0 ? 0 : left_speed);
            right_speed = (right_speed > MAX_SPEED) ? MAX_SPEED : (right_speed < 0 ? 0 : right_speed);

            set_motors(left_speed, right_speed);
        }
    }
}

void init_peripherals() {
    // [Keep the same GPIO and LEDC init code from your previous version here]
    // ... (Omitted for brevity, but required in your actual file)
}

void app_main(void) {
    init_peripherals();

    // Create a Queue to hold 1 integer (the current error)
    // xQueueOverwrite will keep only the freshest data
    sensor_queue = xQueueCreate(1, sizeof(int));

    if (sensor_queue != NULL) {
        // Create Tasks (Assigned to different cores if possible)
        xTaskCreatePinnedToCore(sensor_task, "SensorTask", 4096, NULL, 5, NULL, 0); // Core 0
        xTaskCreatePinnedToCore(motor_task,  "MotorTask",  4096, NULL, 5, NULL, 1); // Core 1
    }
}