// TB6612FNG Motor Driver Pins
const int PWMA = 23;   // Speed control
const int AIN1 = 19;   // Direction 1
const int AIN2 = 18;   // Direction 2
const int STBY = 22;   // Standby

void setup() {
  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(STBY, OUTPUT);
  
  digitalWrite(STBY, HIGH);  // Enable driver
  
  Serial.begin(115200);
  Serial.println("Motor ready. Send commands like: MOTOR_ON_150");
}

void loop() {
  // Listen for commands from Python
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();  // Remove spaces
    
    Serial.print("Received: ");
    Serial.println(command);
    
    // Parse the command
    if (command.startsWith("MOTOR_ON")) {
      // Extract speed (0-255)
      int speed = command.substring(9).toInt();  // "MOTOR_ON_150" -> 150
      
      if (speed < 0) speed = 0;
      if (speed > 255) speed = 255;
      
      // Forward direction
      digitalWrite(AIN1, HIGH);
      digitalWrite(AIN2, LOW);
      analogWrite(PWMA, speed);
      
      Serial.print("Motor ON at speed: ");
      Serial.println(speed);
    }
    
    else if (command == "MOTOR_OFF") {
      digitalWrite(AIN1, LOW);
      digitalWrite(AIN2, LOW);
      analogWrite(PWMA, 0);
      
      Serial.println("Motor OFF");
    }
    
    else if (command.startsWith("MOTOR_REVERSE")) {
      int speed = command.substring(14).toInt();  // "MOTOR_REVERSE_150" -> 150
      
      if (speed < 0) speed = 0;
      if (speed > 255) speed = 255;
      
      // Backward direction
      digitalWrite(AIN1, LOW);
      digitalWrite(AIN2, HIGH);
      analogWrite(PWMA, speed);
      
      Serial.print("Motor REVERSE at speed: ");
      Serial.println(speed);
    }
    
    else {
      Serial.println("Unknown command");
    }
  }
}