#include <Arduino.h>
#include <driver/i2s.h>
#include <FastLED.h>

#define WS 4
#define SCK 5
#define SD 6

#define RGB_PIN 48
#define LED_COUNT 41
#define RGB_BRIGHT 64

#define WHITE_PIN 8
#define WHITE_MAX 115

#define NOISE_MIN 800
#define QUIET_MAX 3500
#define NOISE_MAX 18000

#define GOAL 300
#define PENALTY 0.35

CRGB leds[LED_COUNT];

float volume = 0;
float white = 0;
float progress = 0;

unsigned long lastTime = 0;
unsigned long lastPrint = 0;

void setupMic() {
  i2s_config_t config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = 16000,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = 256,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
  };

  i2s_pin_config_t pins = {
    .bck_io_num = SCK,
    .ws_io_num = WS,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = SD
  };

  i2s_driver_install(I2S_NUM_0, &config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pins);
  i2s_zero_dma_buffer(I2S_NUM_0);
}

float readMic() {
  int32_t data[256];
  size_t bytes = 0;

  i2s_read(I2S_NUM_0, data, sizeof(data), &bytes, 20 / portTICK_PERIOD_MS);

  int count = bytes / 4;

  if (count == 0) {
    return volume;
  }

  double sum = 0;

  for (int i = 0; i < count; i++) {
    float sample = data[i] >> 8;
    sum = sum + sample * sample;
  }

  float sound = sqrt(sum / count);

  return sound;
}

void celebrate() {
  ledcWrite(WHITE_PIN, 15);

  unsigned long start = millis();
  int hue = 0;

  while (millis() - start < 8000) {
    fill_rainbow(leds, LED_COUNT, hue, 7);
    FastLED.show();

    hue = hue + 4;

    delay(15);
  }

  for (int i = 0; i < 3; i++) {
    fill_solid(leds, LED_COUNT, CRGB::Green);
    FastLED.show();

    delay(300);

    FastLED.clear(true);

    delay(250);
  }
}

void showBar(float percent) {
  float lit = percent * LED_COUNT;

  int full = lit;
  float part = lit - full;

  int hue = map(percent * 1000, 0, 1000, 145, 96);

  for (int i = 0; i < LED_COUNT; i++) {
    if (i < full) {
      leds[i] = CHSV(hue, 240, 255);
    }
    else if (i == full && part > 0.02) {
      leds[i] = CHSV(hue, 240, part * 255);
    }
    else {
      leds[i] = CRGB::Black;
    }
  }

  FastLED.show();
}

void setup() {
  Serial.begin(115200);

  ledcAttach(WHITE_PIN, 5000, 8);
  ledcWrite(WHITE_PIN, 0);

  FastLED.addLeds<WS2812B, RGB_PIN, GRB>(leds, LED_COUNT);

  FastLED.setBrightness(RGB_BRIGHT);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 380);
  FastLED.clear(true);

  setupMic();

  lastTime = millis();

  Serial.println("Quiet bar Ready");
}

void loop() {
  unsigned long now = millis();

  float dt = (now - lastTime) / 1000.0;
  lastTime = now;

  float sound = readMic();

  volume = volume * 0.8 + sound * 0.2;

  float level = (volume - NOISE_MIN) / (NOISE_MAX - NOISE_MIN);

  level = constrain(level, 0, 1);

  float target = level * WHITE_MAX;

  white = white * 0.85 + target * 0.15;

  ledcWrite(WHITE_PIN, white);

  if (volume <= QUIET_MAX) {
    progress = progress + dt;
  }
  else {
    progress = progress - dt * PENALTY;
  }

  progress = constrain(progress, 0, GOAL);

  float percent = progress / GOAL;

  if (percent >= 1) {
    celebrate();
    progress = 0;
  }
  else {
    showBar(percent);
  }

  if (now - lastPrint > 250) {
    lastPrint = now;

    Serial.print("Sound: ");
    Serial.print(volume);

    Serial.print(" | White: ");
    Serial.print(white);

    Serial.print(" | Progress: ");
    Serial.print(percent * 100);

    Serial.println("%");
  }
}
