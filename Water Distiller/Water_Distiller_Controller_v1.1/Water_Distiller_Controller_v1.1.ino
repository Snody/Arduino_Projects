const int headerTankSensor = 2;   // Header tank sensor (on/off)
const int collectorTankSensor = 4; // Collector tank sensor (on/off)
const int inletValveRelay = 13;    // Relay control for inlet valve
const int fanHeaterRelay = 12;     // Relay control for fan/heater

unsigned long inletStartTime = 0;
unsigned long fanHeaterOffStartTime = 0;
unsigned long headerTankEmptyStartTime = 0; // Track when header tank becomes empty
bool inletDelayActive = false;
bool fanHeaterOffDelayActive = false;
bool headerTankEmptyTimerActive = false;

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
    inletStartTime = millis(); // Start tracking how long the header tank is empty
    inletDelayActive = true;
  }

  // Open inlet valve only if header tank has been empty for 30 seconds
  if (inletDelayActive && millis() - inletStartTime >= 30000) { // 30 seconds
    digitalWrite(inletValveRelay, HIGH); // Open inlet valve
  }

  // Close inlet valve and reset delay if header tank is Full
  if (!headerTankEmpty) {
    digitalWrite(inletValveRelay, LOW); // Close inlet valve
    inletDelayActive = false;          // Reset delay tracking
  }

  // **Fan & Heater Control**
  if (!headerTankEmpty && collectorTankEmpty) {
    digitalWrite(fanHeaterRelay, HIGH); // Turn ON fan/heater only if header tank is NOT empty and collector tank is empty

    // Start tracking how long the header tank has been empty
    if (!headerTankEmptyTimerActive) {
      headerTankEmptyStartTime = millis();
      headerTankEmptyTimerActive = true;
    }
  } else {
    // Turn OFF fan/heater if header tank is empty or collector tank is full
    digitalWrite(fanHeaterRelay, LOW);
    headerTankEmptyTimerActive = false;

    // Start a 2-minute timer before turning OFF fan/heater
    if (!fanHeaterOffDelayActive) {
      fanHeaterOffStartTime = millis();
      fanHeaterOffDelayActive = true;
    }
  }

  // Turn off fan/heater **after 2 minutes** if header tank is empty
  if (fanHeaterOffDelayActive && millis() - fanHeaterOffStartTime >= 120000) {
    digitalWrite(fanHeaterRelay, LOW);
    fanHeaterOffDelayActive = false;
  }

  // Turn OFF fan/heater if collector tank is full
  if (!collectorTankEmpty) {
    digitalWrite(fanHeaterRelay, LOW);
    fanHeaterOffDelayActive = false;
    headerTankEmptyTimerActive = false; // Reset header tank empty timer
  }

  // Turn OFF fan/heater if header tank has been empty for more than 2 minutes
  if (headerTankEmptyTimerActive && millis() - headerTankEmptyStartTime >= 120000) {
    digitalWrite(fanHeaterRelay, LOW);
    headerTankEmptyTimerActive = false;
  }
}