/*
  PRACTICA 03: SAIDAS DIXITAIS

  O programa controla seis LEDs conectados aos pins dixitais do 12 ao 7.
  O usuario escribe unha cor no monitor serie de Arduino e o LED desa cor
  acendese e apagase varias veces. O tempo de acendido e apagado esta
  controlado por unha variable.

  Empreganse nomes definidos con #define, unha variable String,
  bifurcacions if-else, unha iteracion for e unha funcion auxiliar xeral
  para evitar repetir o codigo de acendido e apagado.

  Autor: Adrián Busto nine
  Data de realizacion: 03/12/2026
*/

// Nomes simbolicos dos pins dixitais
#define LED_VERMELLO 12
#define LED_AMARELO  11
#define LED_VERDE    10
#define LED_AZUL      9
#define LED_BRANCO    8
#define LED_LARANXA   7

// Variables que controlan o tempo e o numero de parpadeos
int tempo = 500;
int repeticions = 5;

// Variable textual para gardar a cor escrita no monitor serie
String cor = "";

/*
  Funcion auxiliar xeral.
  Recibe o pin, o tempo, a cor e o numero de repeticions.
  Serve para todos os LEDs e evita repetir o mesmo codigo.
*/
void parpadearLed(int pinLed, int intervalo, String nomeCor, int veces) {
  Serial.print("LED seleccionado: ");
  Serial.println(nomeCor);

  // Repite o acendido e apagado do LED
  for (int i = 0; i < veces; i++) {
    digitalWrite(pinLed, HIGH); // Acende o LED
    delay(intervalo);           // Espera o tempo indicado

    digitalWrite(pinLed, LOW);  // Apaga o LED
    delay(intervalo);           // Espera antes do seguinte parpadeo
  }

  Serial.println("Parpadeo rematado.");
}

void setup() {
  // Configura os seis pins como saidas dixitais
  pinMode(LED_VERMELLO, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
  pinMode(LED_BRANCO, OUTPUT);
  pinMode(LED_LARANXA, OUTPUT);

  // Inicia a comunicacion co monitor serie
  Serial.begin(9600);
  Serial.setTimeout(100);

  Serial.println("Escribe unha cor:");
  Serial.println("vermello, amarelo, verde, azul, branco ou laranxa");
}

void loop() {
  // Comproba se hai texto dispoñible no monitor serie
  if (Serial.available() > 0) {
    cor = Serial.readString(); // Le a cor escrita polo usuario
    cor.trim();                // Elimina espazos e saltos de liña
    cor.toLowerCase();         // Converte o texto a minusculas

    // Selecciona o LED segundo o valor da variable String
    if (cor == "vermello") {
      parpadearLed(LED_VERMELLO, tempo, cor, repeticions);
    } 
    else if (cor == "amarelo") {
      parpadearLed(LED_AMARELO, tempo, cor, repeticions);
    } 
    else if (cor == "verde") {
      parpadearLed(LED_VERDE, tempo, cor, repeticions);
    } 
    else if (cor == "azul") {
      parpadearLed(LED_AZUL, tempo, cor, repeticions);
    } 
    else if (cor == "branco") {
      parpadearLed(LED_BRANCO, tempo, cor, repeticions);
    } 
    else if (cor == "laranxa") {
      parpadearLed(LED_LARANXA, tempo, cor, repeticions);
    } 
    else {
      Serial.print("Cor non valida: ");
      Serial.println(cor);
    }

    Serial.println("Escribe outra cor:");
  }
}