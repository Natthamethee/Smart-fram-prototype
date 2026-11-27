// Smart Farm - วัดความชื้นดิน แล้วสั่งปั๊มน้ำ

const int SOIL_PIN  = A0;   // ขา analog ของเซนเซอร์ความชื้น
const int LED_WET   = 13;   // ไฟตอนดินชื้นพอ
const int LED_DRY   = 4;    // ไฟตอนดินแห้ง
const int RELAY_PIN = 8;    // รีเลย์ปั๊มน้ำ (active LOW คือ LOW = ปั๊มทำงาน)

const int RAW_DRY = 380;    // ค่าที่อ่านได้ตอนดินแห้ง
const int RAW_WET = 910;    // ค่าที่อ่านได้ตอนดินเปียก
const int WET_LIMIT = 70;   // เกินกี่ % ถือว่าชื้นพอ

void setup() {
  pinMode(LED_WET, OUTPUT);
  pinMode(LED_DRY, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH);  // เริ่มมาให้ปั๊มปิดไว้ก่อน

  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(SOIL_PIN);
  int percent = map(raw, RAW_DRY, RAW_WET, 0, 100);
  percent = constrain(percent, 0, 100);

  Serial.print("Raw Value: ");
  Serial.print(raw);
  Serial.print(" | Moisture: ");
  Serial.println(percent);

  if (percent > WET_LIMIT) {
    // ชื้นพอแล้ว ปิดปั๊ม
    digitalWrite(LED_WET, HIGH);
    digitalWrite(LED_DRY, LOW);
    digitalWrite(RELAY_PIN, HIGH);
  } else {
    // แห้ง เปิดปั๊ม
    digitalWrite(LED_WET, LOW);
    digitalWrite(LED_DRY, HIGH);
    digitalWrite(RELAY_PIN, LOW);
  }

  delay(500);
}
