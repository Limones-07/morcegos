/*
Author: João Pedro Lima <07limones@gmail.com>
*/

#define COMMON_TRIGGER 2

#define E_HEAD A0
#define V_HEAD 3
#define B_HEAD 4
#define CRITICAL_HEAD 35
#define WARNING_HEAD 45
#define CLOSE_HEAD 75

#define E_ARML A1
#define V_ARML 5
#define B_ARML 7
#define CRITICAL_ARML 10
#define WARNING_ARML 20
#define CLOSE_ARML 30

#define E_ARMR A2
#define V_ARMR 6
#define B_ARMR 8
#define CRITICAL_ARMR 10
#define WARNING_ARMR 20
#define CLOSE_ARMR 30

#define E_LEGR A3
#define V_LEGR 9
#define B_LEGR 10
#define CRITICAL_LEGR 35
#define WARNING_LEGR 55
#define CLOSE_LEGR 85

#define E_LEGL A4
#define V_LEGL 11
#define B_LEGL 12
#define CRITICAL_LEGL 30
#define WARNING_LEGL 40
#define CLOSE_LEGL 50

#define LOWER_SENSOR_LIMIT 2
#define GREATER_SENSOR_LIMIT 400

#define VIBRACALL_ANALOG_VALUE(percentage,voltage) (((percentage)*255/100)*(voltage)/5)
#define STRONG_VIBRACALL 100
#define WEAK_VIBRACALL 75

// #define PASSIVE_BUZZER

#define note_C 261
#define note_D 293
#define note_E 329
#define note_F 349
#define note_G 392
#define note_A 440
#define note_B 493

#define DEBUG

typedef struct Member {
  uint8_t echo;
  uint8_t vibracall;
  uint8_t buzzer; 
  const char* description;
  uint8_t critical_distance;
  uint8_t warning_distance;
  uint8_t close_distance;
  bool v_strong_enable;
  bool v_weak_enable;
  bool b_enable;
} Member;

// Disabled both arms and left leg due to hardware failure
Member members[] = {
  {E_HEAD, V_HEAD, B_HEAD, "HEAD", CRITICAL_HEAD, WARNING_HEAD, CLOSE_HEAD},
  // {E_ARML, V_ARML, B_ARML, "ARML", CRITICAL_ARML, WARNING_ARML, CLOSE_ARML},
  // {E_ARMR, V_ARMR, B_ARMR, "ARMR", CRITICAL_ARMR, WARNING_ARMR, CLOSE_ARMR},
  {E_LEGR, V_LEGR, B_LEGR, "LEGR", CRITICAL_LEGR, WARNING_LEGR, CLOSE_LEGR},
  // {E_LEGL, V_LEGL, B_LEGL, "LEGL", CRITICAL_LEGL, WARNING_LEGL, CLOSE_LEGL}
};

void setup() {
  #ifdef DEBUG
  Serial.begin(115200);
  Serial.println("STARTING.");

  Serial.print("- Configuring pins... ");
  #endif
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(COMMON_TRIGGER, OUTPUT);

  Member member;
  for (int i = 0; i < sizeof(members) / sizeof(members[0]); i++) {
    member = members[i];
    pinMode(member.echo, INPUT);
    pinMode(member.vibracall, OUTPUT);
    pinMode(member.buzzer, OUTPUT);
  }
  #ifdef DEBUG
  Serial.println("DONE.");
  Serial.println("End of setup, starting loop.");
  Serial.println("-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=");
  #endif
}

void loop() {
  #ifdef DEBUG
  Serial.println("Loop... ");
  #endif
  digitalWrite(LED_BUILTIN, HIGH);

  // static bool error_led = false;
  Member* member_ptr;
  for (int i = 0; i < sizeof(members) / sizeof(members[0]); i++) {
    member_ptr = &members[i];
    #ifdef DEBUG
    Serial.print("- Running check procedure on ");
    Serial.print(member_ptr->description);
    Serial.println(".");
    #endif

    // Distance parsing process
    #ifdef DEBUG
    Serial.print("-- Parsing distance... ");
    #endif
    noInterrupts();
    digitalWrite(COMMON_TRIGGER, LOW);
    delay(1);
    digitalWrite(COMMON_TRIGGER, HIGH);
    delayMicroseconds(10);
    digitalWrite(COMMON_TRIGGER, LOW);
    int distance = pulseIn(member_ptr->echo, HIGH, 62500) / 58;
    // int distance = pulseIn(member_ptr->echo, HIGH, 1000000) / 58;
    interrupts();
    #ifdef DEBUG
    Serial.println("DONE");
    Serial.print("-- Distance parsed (cm): ");
    Serial.print(distance);
    Serial.println(".");
    // Serial.print("-- Critical distance (cm): ");
    // Serial.print(member_ptr->critical_distance);
    // Serial.println(".");
    // Serial.print("-- Warning distance (cm): ");
    // Serial.print(member_ptr->warning_distance);
    // Serial.println(".");
    // Serial.print("-- Close distance (cm): ");
    // Serial.print(member_ptr->close_distance);
    // Serial.println(".");
    #endif

    // Distance validation process
    if (distance < LOWER_SENSOR_LIMIT || distance > GREATER_SENSOR_LIMIT) {
      #ifdef DEBUG
      Serial.println("-- READING ERROR. Continuing.");
      #endif
      continue;
    }

    //  Critical distance handling
    if (distance < member_ptr->critical_distance) {
      #ifdef DEBUG
      Serial.print("-- Triggering vibracall from at ");
      Serial.print(STRONG_VIBRACALL);
      Serial.print("% of strength... ");
      #endif
      if (!member_ptr->v_strong_enable) {
        // analogWrite(member_ptr->vibracall, (255 * STRONG_VIBRACALL / 100));
        analogWrite(member_ptr->vibracall, 
            VIBRACALL_ANALOG_VALUE(STRONG_VIBRACALL, 5));
        member_ptr->v_strong_enable = true;
      }
      #ifdef DEBUG
      Serial.println("DONE.");
      Serial.print("-- Triggering buzzer...");
      #endif
      if (!member_ptr->b_enable) {
        #ifdef PASSIVE_BUZZER
        tone(member_ptr->buzzer, note_F);
        #endif
        #ifndef PASSIVE_BUZZER
        digitalWrite(member_ptr->buzzer, HIGH);
        #endif
        member_ptr->b_enable = true;
      }
      #ifdef DEBUG
      Serial.println("DONE.");
      #endif
      member_ptr->v_weak_enable = false;
    }

    // Warning distance handling
    else if (distance < member_ptr->warning_distance) {
      #ifdef DEBUG
      Serial.print("-- Triggering vibracall from at ");
      Serial.print(STRONG_VIBRACALL);
      Serial.print("% of strength... ");
      #endif
      if (!member_ptr->v_strong_enable) {
        analogWrite(member_ptr->vibracall, 
            VIBRACALL_ANALOG_VALUE(STRONG_VIBRACALL, 3));
        member_ptr->v_strong_enable = true;
      }
      #ifdef DEBUG
      Serial.println("DONE.");
      Serial.println("-- Scheduling to reset the buzzer.");
      #endif
      member_ptr->v_weak_enable = false;
      member_ptr->b_enable = false;
    }

    // Close distance handling
    else if (distance < member_ptr->close_distance) {
      #ifdef DEBUG
      Serial.print("-- Triggering vibracall at ");
      Serial.print(WEAK_VIBRACALL);
      Serial.print("% of strength... ");
      #endif
      if (!member_ptr->v_weak_enable) {
        analogWrite(member_ptr->vibracall, 
            VIBRACALL_ANALOG_VALUE(WEAK_VIBRACALL, 5));
        member_ptr->v_weak_enable = true;
      }
      #ifdef DEBUG
      Serial.println("DONE");
      Serial.println("-- Scheduling to reset the buzzer.");
      #endif
      member_ptr->v_strong_enable = false;
      member_ptr->b_enable = false;
    }
    else {
      #ifdef DEBUG
      Serial.println("-- Scheduling to reset everything.");
      #endif
      member_ptr->v_strong_enable = false;
      member_ptr->v_weak_enable = false;
      member_ptr->b_enable = false;
    }

    // Resetting process
    #ifdef DEBUG
    Serial.print("-- Resetting outputs... ");
    #endif
    if (!member_ptr->b_enable) {
      #ifdef PASSIVE_BUZZER
      noTone(member_ptr->buzzer);
      #endif
      #ifndef PASSIVE_BUZZER
      digitalWrite(member_ptr->buzzer, LOW);
      #endif
    }
    if (!(member_ptr->v_strong_enable || member_ptr->v_weak_enable)) {
      analogWrite(member_ptr->vibracall, 0);
    }
    #ifdef DEBUG
    Serial.println("DONE.");
    #endif
  }
  #ifdef DEBUG
  Serial.println("Loop DONE!");
  #endif
  digitalWrite(LED_BUILTIN, LOW);
  delay(100);
}
