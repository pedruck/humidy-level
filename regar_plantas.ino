

int OutputPin = 10;
void setup()
{
  pinMode(OutputPin, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  int valor = analogRead(A1);
  Serial.println(valor);

  if (valor > 600)
  {
    digitalWrite(OutputPin, HIGH);
    digitalWrite(LED_BUILTIN, HIGH);
  }
  else
  {
    digitalWrite(OutputPin, LOW);
    digitalWrite(LED_BUILTIN, LOW);
  }
  delay(10000);
}