#include <FastLED.h>

#define LED_PIN     12
#define NUM_LEDS    100
#define FSR_PIN     A0
#define BRIGHTNESS  180

CRGB leds[NUM_LEDS];
int readingsToAvg = 8;

bool pressed = false;
int currentResponse = 0;

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("🔮 Divine Response Light Show Initialized...");

  FastLED.addLeds<WS2812, LED_PIN, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
}

void loop() {
  float adc = readFSR();
  bool isPressed = (adc > 600);

  if (isPressed && !pressed) {
    pressed = true;
    currentResponse = random8(5);  
    Serial.print("✨ Summoning divine presence: ");
    Serial.println(adc);
  }

  if (isPressed) {
    animateDivineResponse(currentResponse); 
  } else {
    if (pressed) {
      fadeToBlackBy(leds, NUM_LEDS, 20);
      FastLED.show();
      delay(50);
    } else {
      fill_solid(leds, NUM_LEDS, CRGB::Black);
      FastLED.show();
    }
    pressed = false;
  }

  delay(10);
}

float readFSR() {
  long sum = 0;
  for (int i = 0; i < readingsToAvg; i++) {
    sum += analogRead(FSR_PIN);
    delay(5);
  }
  return sum / (float)readingsToAvg;
}

void animateDivineResponse(int type) {
  static uint8_t hue = 0;
  hue++;

  switch (type) {

    case 0:
      for (int i = 0; i < NUM_LEDS; i++) {
        if (random8() < 10) leds[i] = CRGB(30, 30, 100); 
        else leds[i].fadeToBlackBy(40);
      }
      if (random8() < 15) {
        int strike = random8(NUM_LEDS);
        for (int j = 0; j < 4; j++) {
          leds[(strike + j) % NUM_LEDS] = CRGB(255, 255, random8(150, 255));
        }
      }
      FastLED.show();
      delay(40);
      break;

    case 1:
      for (int i = 0; i < NUM_LEDS; i++) {
        leds[i] = CHSV((40 + i * 3 + hue / 3) % 255, 200, beatsin8(20, 120, 255));
      }
      FastLED.show();
      delay(30);
      break;

    case 2:
      for (int i = 0; i < NUM_LEDS; i++) {
        byte wave = sin8(i * 10 + hue);
        leds[i] = CHSV(150 + wave / 4, 200, wave);
      }
      FastLED.show();
      delay(35);
      break;

    case 3:
      for (int i = 0; i < NUM_LEDS; i++) {
        if (random8() < 20) leds[i] = CHSV(40 + random8(10), 180, 255);
        else leds[i].fadeToBlackBy(25);
      }
      FastLED.show();
      delay(40);
      break;

    case 4:
      for (int i = 0; i < NUM_LEDS; i++) {
        if (random8() < 30) leds[i] = CHSV(random8(0, 20), 255, random8(150, 255));
        else leds[i].fadeToBlackBy(50);
      }
      FastLED.show();
      delay(30);
      break;
  }
}
