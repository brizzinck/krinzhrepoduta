// ПЗ №7. Датчик вологості ґрунту: 3 світлодіоди і зумер

const int SENSOR = A0;        // аналоговий вихід датчика
const int LED_GREEN = 11;     // зелений: мало вологи
const int LED_YELLOW = 10;    // жовтий: середня вологість
const int LED_RED = 12;       // червоний: критичний рівень
const int PIEZO = 8;          // п'єзо-зумер

const int SENSOR_MAX = 876;   // максимум в симуляторі
const int LEVEL_YELLOW = 40;  // від 40 % світиться жовтий
const int LEVEL_RED = 70;     // від 70 % червоний і сигнал

// вмикає лише потрібний світлодіод: 1 горить, 0 вимкнений
void setLeds(int g, int y, int r) {
  digitalWrite(LED_GREEN, g);
  digitalWrite(LED_YELLOW, y);
  digitalWrite(LED_RED, r);
}

void setup() {
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(SENSOR);              // 0...SENSOR_MAX
  int pct = map(raw, 0, SENSOR_MAX, 0, 100); // у відсотки
  pct = constrain(pct, 0, 100);

  Serial.print("Moisture ");
  Serial.print(raw);
  Serial.print(" = ");
  Serial.print(pct);
  Serial.print("% ");

  if (pct < LEVEL_YELLOW) {
    setLeds(1, 0, 0);
    noTone(PIEZO);
    Serial.println("GREEN");
  } else if (pct < LEVEL_RED) {
    setLeds(0, 1, 0);
    noTone(PIEZO);
    Serial.println("YELLOW");
  } else {
    setLeds(0, 0, 1);
    tone(PIEZO, 1000, 250);              // короткий сигнал
    Serial.println("RED");
  }
  delay(500);
}
