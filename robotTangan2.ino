#include <Servo.h>  
   
// Jumlah servo yang akan digunakan  
const int numServos = 5;  
  
// Buat array servo  
Servo servos[numServos];  
  
// Pin untuk masing-masing servo  
int servoPins[numServos] = {4, 5, 6, 7, 10}; // Sesuaikan pin sesuai kebutuhan  
  
// Pin untuk touch sensor FSRO4  
const int touchSensorPin = A0; // Sesuaikan pin untuk touch sensor  
  
// Array untuk menyimpan posisi awal, target, dan waktu mulai  
int initialPositions[numServos] = {180, 0, 0, 180, 180};  
int targetPositions[numServos] = {0, 180, 180, 0, 0};  
int currentPositions[numServos];  
unsigned long startTime[numServos];  
bool moving[numServos] = {false};  
  
// Konstanta untuk kecepatan gerakan (dalam derajat per milidetik)  
const float speed = 0.1; // Kecepatan yang lebih rendah untuk kontrol yang lebih baik  
const int updateInterval = 10; // Interval pembaruan dalam milidetik  
  
void setup() {  
  // Attach setiap servo ke pin yang sesuai  
  for (int i = 0; i < numServos; i++) {  
    servos[i].attach(servoPins[i]);  
    servos[i].write(initialPositions[i]);  
    currentPositions[i] = initialPositions[i];  
  }  
  
  // Inisialisasi komunikasi serial (opsional untuk debugging)  
  Serial.begin(9600);  
  Serial.println("Servo otomatis bergerak.");  
  
  // Inisialisasi pin untuk touch sensor  
  pinMode(touchSensorPin, INPUT);  
}  
  
void loop() {  
  // Baca status touch sensor  
  int touchValue = analogRead(touchSensorPin);  
    
  // // Menampilkan nilai sensor untuk debugging  
  Serial.print("Touch Sensor Value: ");  
  Serial.println(touchValue);  
  
  // Jika touch sensor ditekan (nilai di atas threshold), gerakan servo ke posisi target  
  if (touchValue > 100 ) { // Sesuaikan threshold sesuai kebutuhan  
    for (int i = 0; i < numServos; i++) {  
      if (!moving[i]) {  
        startTime[i] = millis();  
        moving[i] = true;  
      }  
  
      unsigned long elapsedTime = millis() - startTime[i];  
      int step = (targetPositions[i] > currentPositions[i]) ? 1 : -1;  
      int targetAngle = targetPositions[i];  
  
      // Hitung sudut baru berdasarkan waktu yang telah berlalu  
      int newAngle = currentPositions[i] + (int)(elapsedTime * speed * step);  
  
      // Batasi sudut agar tidak melebihi target  
      if ((step > 0 && newAngle >= targetAngle) || (step < 0 && newAngle <= targetAngle)) {  
        newAngle = targetAngle;  
        moving[i] = false; // Set moving ke false jika mencapai target  
      }  
  
      // Pindahkan servo ke sudut baru  
      if (newAngle != currentPositions[i]) {  
        servos[i].write(newAngle);  
        currentPositions[i] = newAngle;  
      }  
    }  
  } else {  
    // Jika touch sensor dilepas, gerakan servo kembali ke posisi awal  
    for (int i = 0; i < numServos; i++) {   
      if (!moving[i]) {  
        startTime[i] = millis();  
        moving[i] = true;  
      }  
  
      unsigned long elapsedTime = millis() - startTime[i];  
      int step = (initialPositions[i] > currentPositions[i]) ? 1 : -1;  
      int targetAngle = initialPositions[i];  
  
      // Hitung sudut baru berdasarkan waktu yang telah berlalu  
      int newAngle = currentPositions[i] + (int)(elapsedTime * speed * step);  
  
      // Batasi sudut agar tidak melebihi target  
      if ((step > 0 && newAngle >= targetAngle) || (step < 0 && newAngle <= targetAngle)) {  
        newAngle = targetAngle;  
        moving[i] = false; // Set moving ke false jika mencapai target  
      }  
  
      // Pindahkan servo ke sudut baru  
      if (newAngle != currentPositions[i]) {  
        servos[i].write(newAngle);  
        currentPositions[i] = newAngle;   
      }  
    }  
  }  
  
  // Tunggu hingga semua servo mencapai posisi target  
  bool allStopped = true;  
  for (int i = 0; i < numServos; i++) {  
    if (moving[i]) {  
      allStopped = false;  
      break;  
    }  
  }  
  
  delay(updateInterval); // Delay untuk mengurangi beban CPU  
}  
