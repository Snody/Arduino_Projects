const int headerTankSensor = 2;   // Header tank sensor (on/off)
const int collectorTankSensor = 4; // Collector tank sensor (on/off)
const int inletValveRelay = 13;    // Relay control for inlet valve
const int fanHeaterRelay = 12;     // Relay control for fan/heater

unsigned long inletStartTime = 0;
unsigned long fanHeaterOffStartTime = 0;
bool inletDelayActive = false;
bool fanHeaterOffDelayActive = false;

void setup() {
  pinMode(headerTankSensor, INPUT);
  pinMode(collectorTankSensor, INPUT);
  pinMode(inletValveRelay, OUTPUT);
  pinMode(fanHeaterRelay, OUTPUT);

  digitalWrite(inletValveRelay, LOW);  // Ensure inlet is OFF initially
  digitalWrite(fanHeaterRelay, LOW);   // Ensure fan/heater is OFF initially
}

void loop() {
  bool headerTankEmpty = !digitalRead(headerTankSensor);  // Assume LOW = empty
  bool collectorTankEmpty = !digitalRead(collectorTankSensor);

  // **Inlet Valve Control**
  if (headerTankEmpty && !inletDelayActive) {
    inletStartTime = millis();
    inletDelayActive = true;
  }

  if (inletDelayActive && millis() - inletStartTime >= 600000) { // 10 minutes
    digitalWrite(inletValveRelay, HIGH); // Open inlet valve
  }

  if (!headerTankEmpty) {
    digitalWrite(inletValveRelay, LOW); // Close inlet valve
    inletDelayActive = false;
  }

  // **Fan & Heater Control**
  if (!headerTankEmpty) {
    // Start a 2-minute timer before turning OFF fan/heater
    if (!fanHeaterOffDelayActive) {
      fanHeaterOffStartTime = millis();
      fanHeaterOffDelayActive = true;
    }
  } else {
    digitalWrite(fanHeaterRelay, HIGH); // Turn ON fan/heater immediately
    fanHeaterOffDelayActive = false;  // Reset the off delay timer
  }

  // Turn off fan/heater **after 2 minutes** if header tank is empty
  if (fanHeaterOffDelayActive && millis() - fanHeaterOffStartTime >= 120000) {
    digitalWrite(fanHeaterRelay, LOW);
    fanHeaterOffDelayActive = false;
  }

  // Turn OFF immediately if collector tank is full
  if (!collectorTankEmpty) {
    digitalWrite(fanHeaterRelay, LOW);
    fanHeaterOffDelayActive = false;
  }
}