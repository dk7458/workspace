





#include "audio.h"
#include <driver/i2s.h>

// I2S configuration for microphone
#define I2S_PORT I2S_NUM_0
#define I2S_PIN_DATA 34 // GPIO for data pin (adjust as needed)
#define I2S_PIN_BCLK 35 // GPIO for BCLK pin (adjust as needed)
#define I2S_PIN_WS 39   // GPIO for WS/LRCK pin (adjust as needed)

// Audio buffer size
#define AUDIO_BUFFER_SIZE 1024

// Audio initialization function
bool initAudio() {
    i2s_config_t i2s_config = {
        .mode = I2S_MODE_MASTER | I2S_MODE_RX,
        .sample_rate = 16000, // 16kHz sample rate
        .bits_per_sample = 16, // 16-bit samples
        .channel_format = I2S_CHANNEL_FMT_ONLY_RIGHT, // Mono input
        .communication_format = I2S_COMM_FORMAT_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1, // Default interrupt priority
        .dma_buf_count = 8,
        .dma_buf_len = 64,
        .use_apll = false,
        .tx_desc_auto_clear = false,
        .fixed_mclk = 0
    };

    i2s_pin_config_t pin_config = {
        .bck_io_num = I2S_PIN_BCLK,
        .ws_io_num = I2S_PIN_WS,
        .data_out_io_num = -1, // Not used for RX
        .data_in_io_num = I2S_PIN_DATA
    };

    // Initialize I2S driver
    esp_err_t err = i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);
    if (err != ESP_OK) {
        return false;
    }

    // Set pin configuration
    err = i2s_set_pin(I2S_PORT, &pin_config);
    if (err != ESP_OK) {
        return false;
    }

    // Set clock
    err = i2s_set_clk(I2S_PORT, 16000, I2S_BITS_PER_SAMPLE_16BIT, I2S_CHANNEL_MONO);
    if (err != ESP_OK) {
        return false;
    }

    Serial.println("Audio initialized successfully");
    return true;
}

// Function to process audio (for streaming)
void processAudio() {
    // This function would be used to read audio data from I2S
    // and send it to the web server or other destination

    // For now, we'll just read a small buffer to demonstrate
    uint8_t audio_buffer[AUDIO_BUFFER_SIZE];
    size_t bytes_read = 0;

    i2s_read(I2S_PORT, &audio_buffer, AUDIO_BUFFER_SIZE, &bytes_read, portMAX_DELAY);

    // In a real implementation, we would:
    // 1. Read audio data continuously
    // 2. Encode it to a suitable format (e.g., Opus)
    // 3. Send it to the web server for streaming

    // For now, just print the number of bytes read
    Serial.printf("Read %zu bytes from I2S\n", bytes_read);
}





