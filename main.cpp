// Pinos para a placa NodeMCU ESP8266

// Definições dos pinos D para ESP8266/NodeMCU
#define D1 5   // GPIO5
#define D2 4   // GPIO4
#define D3 0   // GPIO0
#define D5 14  // GPIO14
#define D6 12  // GPIO12
#define D7 13  // GPIO13

// Declaração das funções
void handleButtonPress();
void updateTrafficLight();

// Semáforo para Carros
const int CAR_RED_PIN = D1;    // GPIO5
const int CAR_YELLOW_PIN = D2; // GPIO4
const int CAR_GREEN_PIN = D3;  // GPIO0

// Semáforo para Pedestres
const int PED_RED_PIN = D5;    // GPIO14
const int PED_GREEN_PIN = D6;  // GPIO12

// Botão de solicitação
const int BUTTON_PIN = D7;     // GPIO13

// Variáveis para controle do semáforo
int buttonState = 0;
int lastButtonState = 1;  // Estado anterior do botão (1 = HIGH)
unsigned long lastDebounceTime = 0;  // Última vez que o botão mudou de estado
unsigned long debounceDelay = 50;    // Tempo de debounce em milissegundos

// Estados do semáforo
enum TrafficState {
  CAR_GREEN,      // Carros passando (verde)
  CAR_YELLOW,     // Carros parando (amarelo)
  CAR_RED,        // Carros parados (vermelho)
  PED_CROSSING,   // Pedestres atravessando
  PED_BLINKING    // Pedestre piscando (aviso)
};

TrafficState currentState = CAR_GREEN;
unsigned long stateStartTime = 0;

void setup() {
  // Configura os pinos dos LEDs como saídas
  pinMode(CAR_RED_PIN, OUTPUT);
  pinMode(CAR_YELLOW_PIN, OUTPUT);
  pinMode(CAR_GREEN_PIN, OUTPUT);
  pinMode(PED_RED_PIN, OUTPUT);
  pinMode(PED_GREEN_PIN, OUTPUT);

  // Configura o pino do botão como entrada com pull-up interno
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Estado inicial do semáforo: Carros podem passar, pedestres não.
  digitalWrite(CAR_GREEN_PIN, HIGH);
  digitalWrite(CAR_RED_PIN, LOW);
  digitalWrite(CAR_YELLOW_PIN, LOW);
  digitalWrite(PED_RED_PIN, HIGH);
  digitalWrite(PED_GREEN_PIN, LOW);
}

void loop() {
  // Lê o estado atual do botão
  int reading = digitalRead(BUTTON_PIN);

  // Se o estado mudou, reseta o timer de debounce
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  // Se passou tempo suficiente desde a última mudança
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // Se o estado do botão realmente mudou
    if (reading != buttonState) {
      buttonState = reading;

      // Se o botão foi pressionado (LOW)
      if (buttonState == LOW) {
        handleButtonPress();
      }
    }
  }

  // Salva o estado atual para a próxima iteração
  lastButtonState = reading;

  // Gerencia os estados do semáforo
  updateTrafficLight();
}

// Função chamada quando o botão é pressionado
void handleButtonPress() {
  if (currentState == CAR_GREEN) {
    // Se carros estão passando, muda imediatamente para amarelo
    currentState = CAR_YELLOW;
    stateStartTime = millis();
    digitalWrite(CAR_GREEN_PIN, LOW);
    digitalWrite(CAR_YELLOW_PIN, HIGH);
  }
}

// Função que gerencia os estados do semáforo
void updateTrafficLight() {
  unsigned long currentTime = millis();
  
  switch (currentState) {
    case CAR_GREEN:
      // Estado normal - carros passando
      // Só muda quando botão é pressionado
      break;
      
    case CAR_YELLOW:
      // Amarelo por 2 segundos, depois vermelho
      if (currentTime - stateStartTime >= 2000) {
        currentState = CAR_RED;
        stateStartTime = currentTime;
        digitalWrite(CAR_YELLOW_PIN, LOW);
        digitalWrite(CAR_RED_PIN, HIGH);
        digitalWrite(PED_RED_PIN, LOW);
        digitalWrite(PED_GREEN_PIN, HIGH);
      }
      break;
      
    case CAR_RED:
      // Pedestres atravessando por 10 segundos
      if (currentTime - stateStartTime >= 10000) {
        currentState = PED_BLINKING;
        stateStartTime = currentTime;
      }
      break;
      
    case PED_BLINKING:
      // Pisca por 5 segundos (5 piscadas de 0.5s cada)
      if (currentTime - stateStartTime >= 5000) {
        currentState = CAR_GREEN;
        stateStartTime = currentTime;
        digitalWrite(PED_GREEN_PIN, LOW);
        digitalWrite(PED_RED_PIN, HIGH);
        digitalWrite(CAR_RED_PIN, LOW);
        digitalWrite(CAR_GREEN_PIN, HIGH);
      } else {
        // Lógica de piscar
        unsigned long blinkTime = (currentTime - stateStartTime) % 1000;
        if (blinkTime < 500) {
          digitalWrite(PED_GREEN_PIN, HIGH);
        } else {
          digitalWrite(PED_GREEN_PIN, LOW);
        }
      }
      break;
  }
}