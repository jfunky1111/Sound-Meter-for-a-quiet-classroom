#include <Arduino.h>
#include <driver/i2s.h>
#include <FastLED.h>

#define I2S_WS_PIN        4
#define I2S_SCK_PIN       5
#define I2S_SD_PIN        6
#define I2S_PORT          I2S_NUM_0

#define RGB_DATA_PIN      48
#define NUM_RGB_LEDS      41
#define MAX_RGB_BRIGHT    64

#define WHITE_PWM_PIN     8
#define WHITE_PWM_FREQ    5000
#define WHITE_PWM_RES     8
#define MAX_WHITE_DUTY    115

#define NOISE_FLOOR_RAW       800.0f
#define QUIET_THRESHOLD_RAW   3500.0f
#define LOUD_CEILING_RAW      18000.0f
#define GOAL_QUIET_SECONDS    300.0f
#define LOUD_PENALTY_RATE     0.35f

CRGB leds[NUM_RGB_LEDS];

float smoothedVolume = 0.0f;
float currentWhiteDuty = 0.0f;
float progressSeconds = 0.0f;
unsigned long lastUpdateMs = 0;

void setupI2S() {
  const i2s_config_t i2s_config = {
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

  const i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_SCK_PIN,
    .ws_io_num = I2S_WS_PIN,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = I2S_SD_PIN
  };

  i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_PORT, &pin_config);
  i2s_zero_dma_buffer(I2S_PORT);
}

float readMicRMS() {
  int32_t samples[256];
  size_t bytesRead = 0;

  if (i2s_read(I2S_PORT, &samples, sizeof(samples), &bytesRead, 20 / portTICK_PERIOD_MS) != ESP_OK) {
    return smoothedVolume;
  }

  int sampleCount = bytesRead / sizeof(int32_t);
  if (sampleCount == 0) return smoothedVolume;

  double sumSquares = 0.0;
  for (int i = 0; i < sampleCount; i++) {
    int32_t sample24 = samples[i] >> 8;
    sumSquares += (double)sample24 * (double)sample24;
  }

  return sqrt(sumSquares / sampleCount);
}

void playCelebrationAnimation() {
  ledcWrite(WHITE_PWM_PIN, 15);

  unsigned long startCeleb = millis();
  uint8_t baseHue = 0;
  while (millis() - startCeleb < 8000) {
    fill_rainbow(leds, NUM_RGB_LEDS, baseHue, 7);
    FastLED.show();
    baseHue += 4;
    delay(15);
  }

  for (int f = 0; f < 3; f++) {
    fill_solid(leds, NUM_RGB_LEDS, CRGB::Green);
    FastLED.show();
    delay(300);
    FastLED.clear(true);
    delay(250);
  }
}

void renderProgressBar(float ratio) {
  float exactLit = constrain(ratio, 0.0f, 1.0f) * NUM_RGB_LEDS;
  int fullLeds = (int)exactLit;
  float frac = exactLit - fullLeds;

  uint8_t barHue = map((long)(ratio * 1000), 0, 1000, 145, 96);

  for (int i = 0; i < NUM_RGB_LEDS; i++) {
    if (i < fullLeds) {
      leds[i] = CHSV(barHue, 240, 255);
    } else if (i == fullLeds && frac > 0.02f) {
      leds[i] = CHSV(barHue, 240, (uint8_t)(frac * 255));
    } else {
      leds[i] = CRGB::Black;
    }
  }
  FastLED.show();
}

void setup() {
  Serial.begin(115200);

  ledcAttach(WHITE_PWM_PIN, WHITE_PWM_FREQ, WHITE_PWM_RES);
  ledcWrite(WHITE_PWM_PIN, 0);

  FastLED.addLeds<WS2812B, RGB_DATA_PIN, GRB>(leds, NUM_RGB_LEDS);
  FastLED.setBrightness(MAX_RGB_BRIGHT);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 380);
  FastLED.clear(true);

  setupI2S();
  lastUpdateMs = millis();
  Serial.println("QuietBar initialized.");
}

void loop() {
  unsigned long now = millis();
  float dt = (now - lastUpdateMs) / 1000.0f;
  lastUpdateMs = now;

  float rawRMS = readMicRMS();
  smoothedVolume = (0.80f * smoothedVolume) + (0.20f * rawRMS);

  float noiseNorm = (smoothedVolume - NOISE_FLOOR_RAW) / (LOUD_CEILING_RAW - NOISE_FLOOR_RAW);
  noiseNorm = constrain(noiseNorm, 0.0f, 1.0f);
  float targetWhiteDuty = noiseNorm * MAX_WHITE_DUTY;
  currentWhiteDuty = (0.85f * currentWhiteDuty) + (0.15f * targetWhiteDuty);
  ledcWrite(WHITE_PWM_PIN, (uint8_t)currentWhiteDuty);

  if (smoothedVolume <= QUIET_THRESHOLD_RAW) {
    progressSeconds += dt;
  } else {
    progressSeconds -= dt * LOUD_PENALTY_RATE;
  }
  progressSeconds = constrain(progressSeconds, 0.0f, GOAL_QUIET_SECONDS);

  float progressRatio = progressSeconds / GOAL_QUIET_SECONDS;
  if (progressRatio >= 1.0f) {
    playCelebrationAnimation();
    progressSeconds = 0.0f;
  } else {
    renderProgressBar(progressRatio);
  }

  static unsigned long lastPrint = 0;
  if (now - lastPrint > 250) {
    lastPrint = now;
    Serial.printf("RMS: %.0f | WhitePWM: %d/%d | Progress: %.1f%%\n",
                  smoothedVolume, (int)currentWhiteDuty, MAX_WHITE_DUTY, progressRatio * 100.0f);
  }
}
