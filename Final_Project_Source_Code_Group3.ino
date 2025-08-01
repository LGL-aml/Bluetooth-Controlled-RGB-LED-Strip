#include <Adafruit_NeoPixel.h>
#include <SoftwareSerial.h>
#include <FastLED.h>

// Configurations
#define LED_PIN 6
#define NUM_LEDS_PER_STRIP 50
#define NUM_STRIPS 5
#define SOUND_SENSOR_PIN A0
#define LIGHT_SENSOR_PIN A1
#define BLUETOOTH_RX_PIN 10
#define BLUETOOTH_TX_PIN 11

// Bluetooth module
SoftwareSerial bluetooth(BLUETOOTH_RX_PIN, BLUETOOTH_TX_PIN);
// Define effects
enum Effects { STATIC, FADE, RAINBOW, THEATER_CHASE, BLINK, CHASING, MUSIC, DRAW, WAVE, CHASEMUSIC, SPARKLE};
Effects currentEffect = STATIC;

// Create LED strip object
Adafruit_NeoPixel strips[NUM_STRIPS] = {
  Adafruit_NeoPixel(NUM_LEDS_PER_STRIP, LED_PIN, NEO_GRB + NEO_KHZ800),
};

// Variables
int effectSpeed = 100;  // Default effect speed
int brightness = 128;  // Default brightness
char receivedCommand;  // Bluetooth received data
int redValue = 255;    // Default Red value
int greenValue = 0;    // Default Green value
int blueValue = 0;     // Default Blue value
bool ledOn = true;     // LED on/off state
int previousMicValue = 0;

#define NUM_STARS 20       // Number of stars
#define STAR_TWINKLE_SPEED 100 // Speed of twinkling in milliseconds

struct Star {
  int strip;
  int led;
  bool isOn;
};

Star stars[NUM_STARS];


void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);
  for (int i = 0; i < NUM_STRIPS; i++) {
    strips[i].begin();
    strips[i].show();  // Initialize all LEDs to off
  }
  
  pinMode(SOUND_SENSOR_PIN, INPUT);
  pinMode(LIGHT_SENSOR_PIN, INPUT);
}

void loop() {
  // Read sensors
  int soundLevel = analogRead(SOUND_SENSOR_PIN);
  int lightLevel = analogRead(LIGHT_SENSOR_PIN);

  // Adjust speed and brightness based on sensors
  effectSpeed = map(soundLevel, 0, 1023, 10, 200);
  brightness = map(lightLevel,0, 1023, 255, 0);
  bluetooth.println("Brightness: " + brightness);
  // Bluetooth command handling
  if (bluetooth.available()) {
    receivedCommand = bluetooth.read();
    handleBluetoothCommand(receivedCommand);
  }

  // Apply current effect if LEDs are on
  if (ledOn) {
    applyEffect(currentEffect, soundLevel);
  } else {
    turnOffLEDs();
  }

  delay(effectSpeed);
}

void handleBluetoothCommand(char command) {
  // Command format to change LED state or effect
  if (command == '1') {   // Turn LEDs ON
    ledOn = true;
    Serial.println("LEDs turned ON");
  }
  if (command == '0') {   // Turn LEDs OFF
    ledOn = false;
    Serial.println("LEDs turned OFF");
  }
  if (command == '2') {   // STATIC Effect
    currentEffect = STATIC;
  }
  if (command == '3') {   // FADE Effect
    currentEffect = FADE;
  }
  if (command == '4') {   // RAINBOW Effect
    currentEffect = CHASING;
  }
  if (command == '5') {   // THEATER CHASE Effect
    currentEffect = THEATER_CHASE;
  }
  if (command == '6') {   // BLINK Effect
    currentEffect = BLINK;
  }
  if (command == '7') {   // CHASING Effect
    currentEffect = MUSIC;
  }

    if (command == '8') {   // CHASING Effect
    currentEffect = CHASEMUSIC;
  }

   if (command == '9') {   // CHASING Effect
    currentEffect = WAVE;
  }

  if (command == 'A') {   // CHASING Effect
    currentEffect = SPARKLE;
  }

   if (command == 'D') {   // CHASING Effect
    currentEffect = DRAW;
  }

  // Commands to set RGB color
  if (command == 'R') {   // Receive Red color value
    redValue = bluetooth.parseInt();  // Assuming color value is sent as integers
  }
  if (command == 'G') {   // Receive Green color value
    greenValue = bluetooth.parseInt();
  }
  if (command == 'B') {   // Receive Blue color value
    blueValue = bluetooth.parseInt();
  }
}

void applyEffect(Effects effect, int soundLevel) {
  switch (effect) {
    case STATIC:
      setAllLEDs(redValue, greenValue, blueValue);  // Apply user-selected color
      break;
    case FADE:
      fadeEffect();
      break;
    case RAINBOW:
      rainbowEffect();
      break;
    case THEATER_CHASE:
      theaterChaseEffect();
      break;
    case BLINK:
      blinkEffect();
      break;
    case CHASING:
      chasingEffect();
      break;
    case MUSIC:
      musicBarEffect();
      break;
    case DRAW:
    sparkleEffect();
      break;
    case WAVE:
      waveEffect(soundLevel);
      break;
    case CHASEMUSIC:
      chasingMusicEffect();
      break;
    case SPARKLE:
      musicShapeEffect();
      break;
  }
}

// Turn off all LEDs
void turnOffLEDs() {
  for (int i = 0; i < NUM_STRIPS; i++) {
    for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
      strips[i].setPixelColor(j, 0, 0, 0);
    }
    strips[i].show();
  }
}

// LED Effects
void setAllLEDs(uint8_t r, uint8_t g, uint8_t b) {
  for (int i = 0; i < NUM_STRIPS; i++) {
    for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
      strips[i].setPixelColor(j, r, g, b);
    }
    strips[i].show();
  }
}

void fadeEffect() {
  static uint8_t brightness = 0;
  static int fadeDirection = 1;
  brightness += fadeDirection * 5;
  if (brightness == 0 || brightness == 255) fadeDirection = -fadeDirection;

  for (int i = 0; i < NUM_STRIPS; i++) {
    for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
      strips[i].setPixelColor(j, strips[i].Color(brightness, greenValue, blueValue));
    }
    strips[i].show();
  }
}

// void rainbowEffect() {
//   static uint16_t hue = 0;
//   hue++;
//   for (int i = 0; i < NUM_STRIPS; i++) {
//     for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
//       strips[i].setPixelColor(j, strips[i].gamma32(strips[i].ColorHSV(hue + j * 256)));
//     }
//     strips[i].show();
//   }
// }

void rainbowEffect() {
  static uint16_t hue = 0;  // Biến hue thay đổi để tạo màu sắc cầu vồng
  hue++;  // Tăng hue để tạo hiệu ứng màu cầu vồng liên tục

  for (int i = 0; i < NUM_STRIPS; i++) {
    for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
      // Áp dụng màu cầu vồng cho mỗi LED, sử dụng hue để tạo hiệu ứng thay đổi màu sắc
      strips[i].setPixelColor(j, strips[i].ColorHSV(hue + j * 256));
    }
    strips[i].show();  // Cập nhật dải LED với màu mới
  }
}



void theaterChaseEffect() {
  static int position = 0;
  for (int i = 0; i < NUM_STRIPS; i++) {
    for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
      if ((j + position) % 3 == 0) {
        strips[i].setPixelColor(j, redValue, greenValue, blueValue);
      } else {
        strips[i].setPixelColor(j, 0, 0, 0);
      }
    }
    strips[i].show();
  }
  position = (position + 1) % 3;
}

void blinkEffect() {
  static bool state = false;
  state = !state;
  uint32_t color = state ? strips[0].Color(redValue, greenValue, blueValue) : strips[0].Color(0, 0, 0);
  for (int i = 0; i < NUM_STRIPS; i++) {
    for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
      strips[i].setPixelColor(j, color);
    }
    strips[i].show();
  }
}

void chasingEffect() {
  static int head = 0;
  static int tail = -10;
  head = (head + 1) % NUM_LEDS_PER_STRIP;
  tail = (tail + 1) % NUM_LEDS_PER_STRIP;

  for (int i = 0; i < NUM_STRIPS; i++) {
    for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
      if (j == head) {
        strips[i].setPixelColor(j, redValue, greenValue, blueValue);  // Color for head
      } else if (j == tail) {
        strips[i].setPixelColor(j, redValue, greenValue, blueValue);  // Turn off tail
      } else {
        strips[i].setPixelColor(j, 0, 0, 0);  // Turn off other LEDs
      }
    }
    strips[i].show();
  }
}

// void applyMusicBarEffect(int soundLevel) {
//   static int smoothMicValue = 0;
//   smoothMicValue = (smoothMicValue * 0.9) + (soundLevel * 0.1);
//   if (smoothMicValue > 60) {
//     // Hiệu ứng thanh bar nháy theo nhạc
//     int numActiveLeds = map(smoothMicValue, 60, 1023, 1, NUM_LEDS_PER_STRIP); // Số LED sáng tăng theo tín hiệu âm thanh
//     fill_solid(leds, numActiveLeds, CHSV(random8(), 255, 255));                  // Sáng màu ngẫu nhiên
//     fill_solid(leds + numActiveLeds, NUM_LEDS_PER_STRIP - numActiveLeds, CRGB::Black);     // Phần còn lại tắt
//   } else {
//     // Làm mờ LED dần khi không có âm thanh
//     for (int i = 0; i < NUM_LEDS_PER_STRIP; i++) {
//       leds[i].fadeToBlackBy(20);
//     }
//   }
// }

void musicBarEffect() {
  int smoothMicValue = analogRead(SOUND_SENSOR_PIN);  // Read microphone input
  smoothMicValue = (smoothMicValue + previousMicValue) / 2;  // Smooth the value
  
  int numActiveLeds = map(smoothMicValue, 0, 1023, 1, NUM_LEDS_PER_STRIP);
  int color = random(0, 255);  // Randomize color for the effect

  // Apply the effect to each LED strip
  for (int i = 0; i < NUM_STRIPS; i++) {
    for (int j = 0; j < numActiveLeds; j++) {
      strips[i].setPixelColor(j, strips[i].Color(color, random(0, 255), random(0, 255)));
    }
    for (int j = numActiveLeds; j < NUM_LEDS_PER_STRIP; j++) {
      strips[i].setPixelColor(j, 0, 0, 0);  // Turn off the rest
    }
    strips[i].show();
  }

  previousMicValue = smoothMicValue;  // Update previous value for smoothing
}


void waveEffect(int soundLevel) {
  // Map sound level to wave amplitude
  int amplitude = map(soundLevel, 0, 1023, 1, NUM_LEDS_PER_STRIP / 2);
  
  // Static variable to keep track of wave position
  static float wavePhase = 0;
  
  // Wave parameters
  float frequency = 0.2;  // Controls the number of waves
  float speed = 0.1;      // Controls the speed of wave movement
  
  // Update wave phase based on speed
  wavePhase += speed;
  if (wavePhase > TWO_PI) wavePhase -= TWO_PI;
  
  for (int i = 0; i < NUM_STRIPS; i++) {
    for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
      // Calculate sine wave value
      float sineValue = sin(frequency * j + wavePhase);
      
      // Normalize sine value to 0-255
      uint8_t brightness = map((sineValue + 1) * 127.5, 0, 255, 0, 255);
      
      // Adjust brightness based on sound amplitude
      brightness = brightness * amplitude / (NUM_LEDS_PER_STRIP / 2);
      
      // Set LED color with adjusted brightness
      strips[i].setPixelColor(j, strips[i].Color(
        (redValue * brightness) / 255,
        (greenValue * brightness) / 255,
        (blueValue * brightness) / 255
      ));
    }
    strips[i].show();
  }
}

void chasingMusicEffect() {
  static int head = 0;  // Head of the chase (leading ball)
  static int tail = -10;  // Tail of the chase (follows head)
  static int lastMicValue = 0;  // Previous microphone value for smooth transition

  int soundLevel = analogRead(SOUND_SENSOR_PIN);  // Read the sound level
  int smoothMicValue = (soundLevel + lastMicValue) / 2;  // Smooth out the sound data
  lastMicValue = smoothMicValue;  // Update the previous value for next iteration
  
  // If the sound level crosses a threshold, trigger the chasing effect
  if (smoothMicValue > 60) {  // You can adjust this threshold based on your needs
    head = (head + 1) % NUM_LEDS_PER_STRIP;  // Move the head
    if (head == 3 && tail == -10) {  // When head reaches the third LED, start the tail
      tail = 0;
    }
    if (tail != -10) {
      tail = (tail + 1) % NUM_LEDS_PER_STRIP;  // Move the tail
    }
  }

  // Reset the LEDs before applying the new chase pattern
  for (int i = 0; i < NUM_STRIPS; i++) {
    for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
      if (j == head) {
        strips[i].setPixelColor(j, redValue, greenValue, blueValue);  // Head of the chase (leading ball)
      } else if (j == tail) {
        strips[i].setPixelColor(j, redValue, greenValue, blueValue);  // Tail of the chase (follower ball)
      } else {
        strips[i].setPixelColor(j, 0, 0, 0);  // Turn off other LEDs
      }
    }
    strips[i].show();
  }

  // Add a small delay to make the chasing visible
  delay(50);  // Adjust delay for chase speed
}

    // ------------------- Sparkle Effect -------------------
    void sparkleEffect() {
      // Number of sparkles per cycle
      const int numSparkles = 5; // Adjust for desired density
    
      // Randomly select LEDs to sparkle
      for(int i = 0; i < numSparkles; i++) {
        int stripIndex = random(0, NUM_STRIPS);
        int ledIndex = random(0, NUM_LEDS_PER_STRIP);
        
        // Set a random color with random brightness
        uint8_t r = random(0, redValue + 1);
        uint8_t g = random(0, greenValue + 1);
        uint8_t b = random(0, blueValue + 1);
        strips[stripIndex].setPixelColor(ledIndex, strips[stripIndex].Color(r, g, b));
      }
      
      // Update the LED strips to show the sparkles
      for(int i = 0; i < NUM_STRIPS; i++) {
        strips[i].show();
      }
      
      // Brief delay to allow sparkles to appear
      delay(50);
      
      // Fade out the sparkles smoothly
      for(int brightnessLevel = 255; brightnessLevel >= 0; brightnessLevel -= 25) { // Adjust fade steps
        for(int i = 0; i < NUM_STRIPS; i++) {
          for(int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
            // Get current color
            uint32_t color = strips[i].getPixelColor(j);
            uint8_t r = (color >> 16) & 0xFF;
            uint8_t g = (color >> 8) & 0xFF;
            uint8_t b = color & 0xFF;
            
            // Apply fading
            r = map(r, 0, 255, 0, brightnessLevel);
            g = map(g, 0, 255, 0, brightnessLevel);
            b = map(b, 0, 255, 0, brightnessLevel);
            
            // Set faded color
            strips[i].setPixelColor(j, r, g, b);
          }
          strips[i].show();
        }
        delay(30); // Adjust fade speed
      }
    }





void musicShapeEffect() {
      int soundLevel = analogRead(SOUND_SENSOR_PIN);  // Read sound signal
      int smoothMicValue = (soundLevel + previousMicValue) / 2;  // Smooth signal
      previousMicValue = smoothMicValue;  // Update for next iteration
    
      // Calculate the size of the square based on sound level
      if (smoothMicValue > 60) {  // If sound intensity exceeds threshold
        // Draw a square on the LED strip
        for (int i = 0; i < NUM_LEDS_PER_STRIP; i++) {
          int color = (i % 2 == 0) ? strips[0].Color(255, 0, 0) : strips[0].Color(0, 255, 0);  // Red and Green
          strips[0].setPixelColor(i, color);
        }
        strips[0].show();  // Update LED strip
        delay(100);  // Time to display the shape
        for (int i = 0; i < NUM_LEDS_PER_STRIP; i++) {
          strips[0].setPixelColor(i, 0, 0, 0);  // Turn off LEDs
        }
        strips[0].show();
      }
    }




