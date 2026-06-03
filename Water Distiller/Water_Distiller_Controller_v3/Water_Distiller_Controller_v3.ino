const int headerTankSensor = 2;   // Header tank sensor (on/off)
const int collectorTankSensor = 4; // Collector tank sensor (on/off)
const int inletValveRelay = 13;    // Relay control for inlet valve
const int fanHeaterRelay = 12;     // Relay control for fan/heater
const int faultLED = 10;           // Fault LED pin

bool initialTankFillComplete = false; // Tracks if the initial tank fill is complete
unsigned long headerTankLowStartTime = 0; // Timer for when the header tank becomes low
bool headerTankLowTimerActive = false;

void setup() {
  pinMode(headerTankSensor, INPUT);
  pinMode(collectorTankSensor, INPUT);
  pinMode(inletValveRelay, OUTPUT);
  pinMode(fanHeaterRelay, OUTPUT);
  pinMode(faultLED, OUTPUT);

  digitalWrite(inletValveRelay, LOW);  // Ensure inlet is OFF initially
  digitalWrite(fanHeaterRelay, LOW);   // Ensure fan/heater is OFF initially
  digitalWrite(faultLED, LOW);         // Ensure fault LED is OFF initially
}

void loop() {
  bool headerTankEmpty = !digitalRead(headerTankSensor);  // Assume LOW = empty
  bool collectorTankEmpty = !digitalRead(collectorTankSensor);

  // **Initial Header Tank Fill**
  if (!initialTankFillComplete) {
    if (headerTankEmpty) {
      digitalWrite(inletValveRelay, HIGH); // Fill the header tank
    } else {
      digitalWrite(inletValveRelay, LOW); // Stop filling when full
      initialTankFillComplete = true;    // Mark initial fill as complete
    }
    return; // Exit the loop until the initial fill is complete
  }

  // **Header Tank Low Logic**
  if (headerTankEmpty) {
    if (!headerTankLowTimerActive) {
      headerTankLowStartTime = millis(); // Start the 60-second timer
      headerTankLowTimerActive = true;
    }

    // After 60 seconds, open the inlet valve to refill the header tank
    if (millis() - headerTankLowStartTime >= 60000) { // 60 seconds
      digitalWrite(inletValveRelay, HIGH); // Open inlet valve to refill the tank
    }
  } else {
    // Reset the timer and close the inlet valve when the header tank is full
    headerTankLowTimerActive = false;
    digitalWrite(inletValveRelay, LOW);
  }

  // **Fan & Heater Control**
  if (!collectorTankEmpty) {
    // Turn OFF fan/heater if the collector tank is full
    digitalWrite(fanHeaterRelay, LOW);
  } else {
    // Keep fan/heater ON regardless of header tank state
    digitalWrite(fanHeaterRelay, HIGH);
  }
}