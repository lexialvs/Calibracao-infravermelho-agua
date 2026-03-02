/ ====== CONFIGURAÇÕES ======
const int pinSensor = A0;       // pino de leitura do sensor
const float R = 270.0;          // resistor (ohms)
const float Tmin = 0.0;         // temperatura mínima correspondente a 4 mA
const float Tmax = 1200.0;      // temperatura máxima correspondente a 20 mA
const float Imin = 4.0;         // corrente mínima em mA
const float Imax = 20.0;        // corrente máxima em mA

// ====== CALIBRAÇÃO (ÁGUA) ======
// Curva da imagem: T_IR = 0.9272 * T_real - 12.751
// Inversa: T_real = (T_IR + 12.751) / 0.9272
const float CAL_OFFSET = 12.751;  // soma no numerador
const float CAL_SLOPE  = 0.9272;  // divisor
// ==============================

bool rodando = false;           // controla start/pause
unsigned long tempoInicial = 0; // tempo de início da medição
unsigned long tempoPausado = 0; // acumula o tempo pausado

void setup() {
  Serial.begin(9600);
  Serial.println("===== SENSOR 4-20mA - CALIBRACAO AGUA =====");
  Serial.println("Digite:");
  Serial.println("'s' para START");
  Serial.println("'p' para PAUSE");
  Serial.println("'r' para RESET");
  Serial.println("--------------------------------------------");
}

void loop() {
  // --- Leitura dos comandos via Serial ---
  if (Serial.available() > 0) {
    char comando = Serial.read();
    comando = tolower(comando);

    if (comando == 's') {
      if (!rodando) {
        rodando = true;
        tempoInicial = millis() - tempoPausado;
        Serial.println("▶️  Medicao INICIADA");
      }
    }
    else if (comando == 'p') {
      if (rodando) {
        rodando = false;
        tempoPausado = millis() - tempoInicial;
        Serial.println("⏸️  Medicao PAUSADA");
      }
    }
    else if (comando == 'r') {
      rodando = false;
      tempoInicial = 0;
      tempoPausado = 0;
      Serial.println("🔄  Medicao RESETADA");
    }
  }

  // --- Leitura e exibição dos dados ---
  if (rodando) {
    int leituraADC = analogRead(pinSensor);
    float tensao = leituraADC * (5.0 / 1023.0);
    float correnteA = tensao / R;
    float corrente_mA = correnteA * 1000.0;

    // Temperatura "crua" (modelo ideal do sensor)
    float tempIR = (corrente_mA - Imin) * (Tmax - Tmin) / (Imax - Imin) + Tmin;
    if (tempIR < 0) tempIR = 0;

    // Temperatura corrigida pela calibração da água
    float tempCorrigida = (tempIR + CAL_OFFSET) / CAL_SLOPE;
    if (tempCorrigida < 0) tempCorrigida = 0;

    unsigned long tempoAtual = (millis() - tempoInicial) / 1000;

    // imprime dados
    Serial.print("Tempo: ");
    Serial.print(tempoAtual);
    Serial.print(" s | Tensao: ");
    Serial.print(tensao, 3);
    Serial.print(" V | Corrente: ");
    Serial.print(corrente_mA, 2);
    Serial.print(" mA | T_IR (crua): ");
    Serial.print(tempIR, 1);
    Serial.print(" °C | T_corrigida (agua): ");
    Serial.print(tempCorrigida, 1);
    Serial.println(" °C");

    delay(1000);
  }
}
