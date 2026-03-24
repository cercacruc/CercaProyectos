#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <BluetoothSerial.h>
#include <LiquidCrystal_I2C.h>

//Declaraciones
LiquidCrystal_I2C lcd(0x27, 16, 2);
BluetoothSerial SerialBT;

const char* ssid = "Gordillo";
const char* password = "17200407";


bool estabaConectado = false;

//const int SDA = 21;
//const int SCL = 22;

void setup(){
  Serial.begin(115200);
  
  //WiFI
  WiFi.begin(ssid, password);
  Serial.print("Conectando");

  while (WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n¡WiFi conectado!");
  Serial.print("IP: ");
  Serial.print(WiFi.localIP());

  //Bluetooth
  SerialBT.begin("ESP32_Rodrigo");
  Serial.println("Bluetooth activado, esperando conexión...");
  

  //Pantalla LCD
  Wire.begin(21, 22);
  Serial.println("Iniciando la comunicación I2C...");
  lcd.init();
  delay(100);
  lcd.backlight();

  lcd.clear();
  
  if (WiFi.status() == WL_CONNECTED){
    lcd.setCursor(0,0);
    lcd.print("WiFi");
    lcd.setCursor(0,1);
    lcd.print("Conectado");

    delay(1000);
    lcd.clear();
  }

}

String mensaje = "";
void loop(){

  bool conectado = SerialBT.hasClient();

  // 🔵 Detecta cuando recién se conecta
  if (conectado && !estabaConectado) {
    Serial.println("Cliente conectado!");

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Bluetooth");
    lcd.setCursor(0,1);
    lcd.print("Conectado");

    delay(1000); // Espera 10 segundos para que el cliente pueda enviar un mensaje
    lcd.clear();
  }

  // 🔴 Detecta cuando se desconecta (opcional)
  if (!conectado && estabaConectado) {
    Serial.println("Cliente desconectado!");

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Bluetooth");
    lcd.setCursor(0,1);
    lcd.print("Desconectado");

    delay(1000); // Espera 10 segundos antes de limpiar la pantalla
    lcd.clear();
  }

  estabaConectado = conectado;

  // 📩 Manejo de mensajes
  while (SerialBT.available()){
    char c = SerialBT.read();

    if (c == '\n') {

      lcd.clear();

      lcd.setCursor(0,0);
      lcd.print(mensaje.substring(0,16));
          
      lcd.setCursor(0,1);
      lcd.print(mensaje.substring(16,32));

      mensaje = "";

    } else {
      mensaje += c;
    }
  }
}