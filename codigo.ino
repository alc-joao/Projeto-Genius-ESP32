#define BUZZER 4

const int leds[4] = {23, 22, 21, 19};   // verde, vermelho, amarelo, azul
const int botoes[4] = {18, 5, 17, 16};  // verde, vermelho, amarelo, azul
const int tons[4] = {262, 330, 392, 523};

const int segA = 32;
const int segB = 33;
const int segC = 25;
const int segD = 26;
const int segE = 27;
const int segF = 14;
const int segG = 12;

const int segmentos[7] = {segA, segB, segC, segD, segE, segF, segG};

const int digitoDezena = 13;
const int digitoUnidade = 2;

const bool COMMON_CATHODE = false;

// a b c d e f g
const bool numeros[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

const int TAM_MAX = 100;
int sequencia[TAM_MAX];
int fase = 0;
int dificuldade = 0;
bool jogoIniciado = false;

int valorDisplay = 0;
unsigned long ultimoRefresh = 0;
bool mostrandoDezena = true;

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 4; i++) {
    pinMode(leds[i], OUTPUT);
    pinMode(botoes[i], INPUT_PULLUP);
    digitalWrite(leds[i], LOW);
  }

  for (int i = 0; i < 7; i++) {
    pinMode(segmentos[i], OUTPUT);
  }

  pinMode(digitoDezena, OUTPUT);
  pinMode(digitoUnidade, OUTPUT);

  pinMode(BUZZER, OUTPUT);
  randomSeed(micros());

  desligarDigitos();
  limparSegmentos();
  mostrarNumero(0);

  Serial.println("=== GENIUS ESP32 ===");
  Serial.println("Escolha a dificuldade:");
  Serial.println("1 - Facil");
  Serial.println("2 - Medio");
  Serial.println("3 - Dificil");
  Serial.println("4 - Insano");
  Serial.println("Depois digite s para iniciar");
  Serial.println("Durante o jogo: g r y b");
}

void loop() {
  atualizarDisplay();

  if (!jogoIniciado) {
    menuInicial();
    return;
  }

  fase++;
  if (fase > TAM_MAX) fase = TAM_MAX;

  sequencia[fase - 1] = random(0, 4);

  mostrarNumero(fase);

  Serial.print("Fase: ");
  Serial.println(fase);

  delayComDisplay(500);
  mostrarSequencia();

  if (lerSequenciaJogador()) {
    Serial.println("Acertou!");
    tocarAcerto();
    delayComDisplay(800);
  } else {
    gameOver();
  }
}

void menuInicial() {
  atualizarDisplay();

  if (Serial.available()) {
    char c = tolower(Serial.read());

    if (c >= '1' && c <= '4') {
      dificuldade = c - '0';
      Serial.print("Dificuldade escolhida: ");
      Serial.println(nomeDificuldade());
    }

    if (c == 's') {
      if (dificuldade == 0) {
        Serial.println("Escolha uma dificuldade primeiro.");
      } else {
        iniciarJogo();
      }
    }
  }
}

void iniciarJogo() {
  fase = 0;
  jogoIniciado = true;
  mostrarNumero(0);
  Serial.println("Jogo iniciado!");
  animacaoInicio();
}

int tempoDificuldade() {
  switch (dificuldade) {
    case 1: return 700;
    case 2: return 500;
    case 3: return 300;
    case 4: return 180;
    default: return 500;
  }
}

const char* nomeDificuldade() {
  switch (dificuldade) {
    case 1: return "Facil";
    case 2: return "Medio";
    case 3: return "Dificil";
    case 4: return "Insano";
    default: return "Nao definida";
  }
}

void mostrarSequencia() {
  int tempo = tempoDificuldade();

  Serial.println("Mostrando sequencia...");

  for (int i = 0; i < fase; i++) {
    piscarCor(sequencia[i], tempo);
    delayComDisplay(150);
  }

  Serial.println("Sua vez!");
}

bool lerSequenciaJogador() {
  for (int i = 0; i < fase; i++) {
    int entrada = esperarEntradaJogador();

    if (entrada != sequencia[i]) {
      return false;
    }
  }
  return true;
}

int esperarEntradaJogador() {
  while (true) {
    atualizarDisplay();

    for (int i = 0; i < 4; i++) {
      if (digitalRead(botoes[i]) == LOW) {
        delayComDisplay(25);

        while (digitalRead(botoes[i]) == LOW) {
          atualizarDisplay();
          delay(1);
        }

        delayComDisplay(25);
        piscarCor(i, 250);
        return i;
      }
    }

    if (Serial.available()) {
      char c = tolower(Serial.read());

      if (c == 'g') {
        piscarCor(0, 250);
        return 0;
      }
      if (c == 'r') {
        piscarCor(1, 250);
        return 1;
      }
      if (c == 'y') {
        piscarCor(2, 250);
        return 2;
      }
      if (c == 'b') {
        piscarCor(3, 250);
        return 3;
      }
    }
  }
}

void piscarCor(int cor, int tempo) {
  digitalWrite(leds[cor], HIGH);
  tone(BUZZER, tons[cor]);
  delayComDisplay(tempo);
  digitalWrite(leds[cor], LOW);
  noTone(BUZZER);
}

void tocarAcerto() {
  tone(BUZZER, 800);
  delayComDisplay(120);
  tone(BUZZER, 1000);
  delayComDisplay(120);
  noTone(BUZZER);
}

void animacaoInicio() {
  for (int i = 0; i < 4; i++) {
    piscarCor(i, 120);
    delayComDisplay(50);
  }
  for (int i = 3; i >= 0; i--) {
    piscarCor(i, 120);
    delayComDisplay(50);
  }
}

void gameOver() {
  Serial.println("GAME OVER");
  Serial.print("Voce chegou na fase ");
  Serial.println(fase);
  Serial.print("Dificuldade usada: ");
  Serial.println(nomeDificuldade());

  for (int j = 0; j < 3; j++) {
    limparSegmentos();
    for (int i = 0; i < 4; i++) {
      digitalWrite(leds[i], HIGH);
    }
    tone(BUZZER, 150);
    delayComDisplay(250);

    mostrarNumero(fase);
    for (int i = 0; i < 4; i++) {
      digitalWrite(leds[i], LOW);
    }
    noTone(BUZZER);
    delayComDisplay(250);
  }

  jogoIniciado = false;
  fase = 0;
  dificuldade = 0;
  mostrarNumero(0);

  Serial.println("Escolha nova dificuldade e digite s para reiniciar.");
}

void mostrarNumero(int n) {
  if (n < 0) n = 0;
  if (n > 99) n = 99;
  valorDisplay = n;
}

void atualizarDisplay() {
  if (micros() - ultimoRefresh < 3000) return;
  ultimoRefresh = micros();

  int dezena = valorDisplay / 10;
  int unidade = valorDisplay % 10;

  desligarDigitos();

  if (mostrandoDezena) {
    aplicarSegmentos(dezena);
    habilitarDigito(digitoDezena);
  } else {
    aplicarSegmentos(unidade);
    habilitarDigito(digitoUnidade);
  }

  mostrandoDezena = !mostrandoDezena;
}

void aplicarSegmentos(int n) {
  for (int i = 0; i < 7; i++) {
    bool acende = numeros[n][i];

    if (COMMON_CATHODE) {
      digitalWrite(segmentos[i], acende ? HIGH : LOW);
    } else {
      digitalWrite(segmentos[i], acende ? LOW : HIGH);
    }
  }
}

void habilitarDigito(int pino) {
  if (COMMON_CATHODE) {
    digitalWrite(pino, LOW);
  } else {
    digitalWrite(pino, HIGH);
  }
}

void desligarDigitos() {
  if (COMMON_CATHODE) {
    digitalWrite(digitoDezena, HIGH);
    digitalWrite(digitoUnidade, HIGH);
  } else {
    digitalWrite(digitoDezena, LOW);
    digitalWrite(digitoUnidade, LOW);
  }
}

void limparSegmentos() {
  for (int i = 0; i < 7; i++) {
    if (COMMON_CATHODE) {
      digitalWrite(segmentos[i], LOW);
    } else {
      digitalWrite(segmentos[i], HIGH);
    }
  }
}

void delayComDisplay(unsigned long tempo) {
  unsigned long inicio = millis();
  while (millis() - inicio < tempo) {
    atualizarDisplay();
    delay(1);
  }
}