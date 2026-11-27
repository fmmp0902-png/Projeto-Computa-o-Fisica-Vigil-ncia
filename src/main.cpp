// Vigilância / controlo — firmware
// O Arduino faz duas coisas:
//   1) lê o sensor PIR e avisa o computador:  "PIR,1\n" (movimento) / "PIR,0\n" (sem movimento)
//   2) recebe comandos do computador e toca no speaker:  "T,<freq Hz>,<duração ms>\n"
//
// Ligações (Arduino Uno):
//   PIR  OUT -> pino 2   (VCC -> 5V, GND -> GND)
//   Speaker  -> pino 8 (em série com uma resistência de ~100-220 ohm) e GND
//
// Nota ESP32: tone() não existe da mesma forma. Usa ledcAttachPin(PIN_SPK, 0)
// no setup e ledcWriteTone(0, freq) / ledcWriteTone(0, 0) para parar.

#include <Arduino.h>

const uint8_t PIN_PIR = 2;
const uint8_t PIN_SPK = 8;

bool ultimoPir = false;
char linha[32];
uint8_t n = 0;

void processaLinha(const char *l) {
  // formato: T,freq,ms
  if (l[0] == 'T' && l[1] == ',') {
    long freq = 0, ms = 0;
    if (sscanf(l + 2, "%ld,%ld", &freq, &ms) == 2 && freq >= 31 && ms > 0) {
      tone(PIN_SPK, (unsigned int)freq, (unsigned long)ms);  // não bloqueante
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_SPK, OUTPUT);
}

void loop() {
  // 1) PIR -> computador (só quando muda de estado)
  bool pir = digitalRead(PIN_PIR) == HIGH;
  if (pir != ultimoPir) {
    ultimoPir = pir;
    Serial.print("PIR,");
    Serial.println(pir ? 1 : 0);
  }

  // 2) computador -> speaker
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      linha[n] = '\0';
      processaLinha(linha);
      n = 0;
    } else if (c != '\r' && n < sizeof(linha) - 1) {
      linha[n++] = c;
    }
  }
}
