#include "BaseController.h"


void BaseController::begin(int speedCount) { 
    Serial.println("BaseController: begin");
}

void BaseController::open(int speed) { 
    Serial.println("BaseController: open");
}

void BaseController::close() {   
    Serial.println("BaseController: close");        
}

