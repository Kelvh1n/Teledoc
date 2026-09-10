#include <WiFi.h>
#include <WiFiUdp.h>
#include <driver/i2s.h>

const char* ssid = "KINGDOM";
const char* password = "Kingdom2026";
const char* computerIP = "192.168.1.101"; // Your PC's IP

WiFiUDP udpTX; // For sending
WiFiUDP udpRX; // For receiving

#define I2S_WS 15
#define I2S_SCK 14
#define I2S_SD_IN 32  // Mic
#define I2S_SD_OUT 27 // Amp

void audioSendTask(void *pvParameters) {
  uint8_t buffer[512];
  size_t bytesRead;
  while (true) {
    i2s_read(I2S_NUM_0, &buffer, sizeof(buffer), &bytesRead, portMAX_DELAY);
    udpTX.beginPacket(computerIP, 4444);
    udpTX.write(buffer, bytesRead);
    udpTX.endPacket();
  }
}

void audioReceiveTask(void *pvParameters) {
    uint8_t buffer[512];
    size_t bytesWritten;
    int packetCounter = 0;
    int silenceCounter = 0;
    
    Serial.println("[ESP LOG] Audio Receive Task Started on Core 1");
    
    while (true) {
        int packetSize = udpRX.parsePacket();
        
        if (packetSize > 0) {
            // WE GOT A PACKET!
            udpRX.read(buffer, sizeof(buffer));
            i2s_write(I2S_NUM_0, buffer, packetSize, &bytesWritten, portMAX_DELAY);
            
            packetCounter++;
            if (packetCounter % 50 == 0) { // Print roughly once per second
                Serial.printf("[ESP LOG] SUCCESS: Received 50 audio packets. Last size: %d bytes\n", packetSize);
            }
            silenceCounter = 0; // Reset silence tracker
            
        } else {
            // NO PACKET ARRIVED
            memset(buffer, 0, sizeof(buffer));
            i2s_write(I2S_NUM_0, buffer, sizeof(buffer), &bytesWritten, portMAX_DELAY);
            vTaskDelay(5 / portTICK_PERIOD_MS); 
            
            silenceCounter++;
            if (silenceCounter % 200 == 0) { // Print roughly once per second when idle
                Serial.println("[ESP WARNING] Starvation: Waiting for UDP packets from PC...");
            }
        }
    }
}

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  udpRX.begin(4445);

  // I2S Duplex Configuration
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX | I2S_MODE_RX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 8,
    .dma_buf_len = 512
  };

  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_SCK,
    .ws_io_num = I2S_WS,
    .data_out_num = I2S_SD_OUT,
    .data_in_num = I2S_SD_IN
  };

  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);

  // Create Tasks on separate cores
  xTaskCreatePinnedToCore(audioSendTask, "SendTask", 4096, NULL, 1, NULL, 0); // Core 0
  xTaskCreatePinnedToCore(audioReceiveTask, "RecvTask", 4096, NULL, 1, NULL, 1); // Core 1
}

void loop() {
  // Main loop stays empty; FreeRTOS handles the tasks
}
