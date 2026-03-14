#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int trigPin = 27;
const int echoPin = 14;
const int buzzerPin = 26;

#define SOUND_SPEED 0.034
#define CM_TO_INCH 0.39701

const int freq = 10000;
const int ledChannel = 0;
const int resolution = 8;

unsigned int ms = 0;

long duration;
float distanceCm;
float distanceInch;

void setup() {
	Serial.begin(115200);

	pinMode(trigPin, OUTPUT);
	pinMode(echoPin, INPUT);
	pinMode(buzzerPin, OUTPUT);

	Wire.begin(32, 33);

	if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
		Serial.println(F("SSD1306 allocation failed"));
		for(;;);
	}

	delay(500);
	display.clearDisplay();

	display.setTextSize(1);
	display.setTextColor(WHITE);
}

void loop() {
	unsigned int currentMs = millis();

	if (currentMs - ms > 500) {
		ms = currentMs;

		digitalWrite(trigPin, LOW);
		delayMicroseconds(2);
		digitalWrite(trigPin, HIGH);
		delayMicroseconds(10);
		digitalWrite(trigPin, LOW);

		duration = pulseIn(echoPin, HIGH);

		distanceCm = duration * SOUND_SPEED/2;
		distanceInch = distanceCm * CM_TO_INCH;

		Serial.print("Distance (cm): ");
		Serial.println(distanceCm);
		Serial.print("Distance (inch): ");
		Serial.println(distanceInch);

		display.clearDisplay();
		display.setCursor(0, 25);

		display.print(distanceCm);
		display.println(" cm");

		display.print(distanceInch);
		display.print(" in");

		display.display();
	}


	if (distanceCm < 50) {
		digitalWrite(buzzerPin, HIGH);
	} else {
		digitalWrite(buzzerPin, LOW);
	}
}
